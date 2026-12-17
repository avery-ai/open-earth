import {Document,NodeIO} from '@gltf-transform/core'
import {validateBytes} from 'gltf-validator'
import fs from 'node:fs'
import assert from 'node:assert/strict'
import {execFileSync} from 'node:child_process'
import {endianness} from 'node:os'

assert.equal(endianness(),'LE')
fs.mkdirSync('output',{recursive:true})
const exe='output/block'+(process.platform==='win32'?'.exe':'')
execFileSync(process.env.CXX||'c++',['-std=c++17','-O2','brooklyn/export.cpp','-o',exe],{stdio:'inherit'})
execFileSync(exe,['output/street.bin'],{stdio:'inherit'})
const raw=fs.readFileSync('output/street.bin')
let offset=0
function read(Type,n){
 const values=new Type(raw.buffer,raw.byteOffset+offset,n)
 offset+=values.byteLength
 return values
}
const ends=read(Uint32Array,29), buildings=read(Float32Array,ends.at(-1)*8)
const [quads,branches,order]=read(Uint32Array,3)
const street=read(Float32Array,quads*12),wood=read(Float32Array,branches*12),indices=read(Uint32Array,order)
const solids=read(Float32Array,29*6)
assert.equal(offset,raw.length)
const doc=new Document(),buf=doc.createBuffer(),scene=doc.createScene('Third Street')
doc.getRoot().setDefaultScene(scene)
const mats=new Map(),textures=new Map()
function material(k){
 if(mats.has(k))return mats.get(k)
 const m=doc.createMaterial('Surface '+k).setDoubleSided(true).setMetallicFactor(k===3?.45:0).setRoughnessFactor(k===5?.16:.84)
 if(k===8)m.setEmissiveFactor([1,.72,.35])
 const photo=({2:0,22:1,23:3,24:2})[k]
 if(photo!==undefined){
  if(!textures.has(photo))textures.set(photo,doc.createTexture().setMimeType('image/jpeg').setImage(fs.readFileSync('brooklyn/materials/'+photo+'.jpg')))
  m.setBaseColorTexture(textures.get(photo))
 }
 mats.set(k,m)
 return m
}
function attr(type,data){return doc.createAccessor().setType(type).setArray(data).setBuffer(buf)}
function add(name,data,start,end,order=null){
 const groups=new Map(),mesh=doc.createMesh(name)
 for(let i=start;i<end;i++){
  const j=i*12,k=order?25:data[j+3]
  if(!groups.has(k))groups.set(k,{p:[],n:[],uv:[],color:[],ids:[]})
  const g=groups.get(k)
  // Undo the original stage rotation. X follows the street; Y is up.
  const rotate=(x,y,z)=>[.771246*x-.636537*z,y,.636537*x+.771246*z]
  g.p.push(...rotate(data[j],data[j+1],data[j+2]))
  g.n.push(...rotate(data[j+4],data[j+5],data[j+6]))
  const pigment=order?0x634e3b:data[j+7]
  for(const shift of [16,8,0])g.color.push(((pigment>>>shift&255)/255)**2.2)
  if([2,22,23,24].includes(k)){
   const scale=k===2?2:4
   g.uv.push(data[j+8]/scale,-data[j+9]/scale)
  }
  if(!order&&i%4===3){
   const v=g.p.length/3-4
   g.ids.push(v,v+1,v+2,v,v+2,v+3)
  }
 }
 for(const [k,g] of groups){
  const p=doc.createPrimitive().setMaterial(material(k))
  for(const [s,a] of [['POSITION',g.p],['NORMAL',g.n],['COLOR_0',g.color]]){
   assert(a.every(Number.isFinite));p.setAttribute(s,attr('VEC3',Float32Array.from(a)))
  }
  if(g.uv.length)p.setAttribute('TEXCOORD_0',attr('VEC2',Float32Array.from(g.uv)))
  p.setIndices(attr('SCALAR',order||Uint32Array.from(g.ids)))
  mesh.addPrimitive(p)
 }
 scene.addChild(doc.createNode(name).setMesh(mesh))
}
const boxes=[]
for(let i=0;i<ends.length;i++){
 const name='Brownstone_'+(i+1)
 add(name,buildings,i?ends[i-1]/6*4:0,ends[i]/6*4)
 boxes.push({name,center:Array.from(solids.slice(i*6,i*6+3)),size:Array.from(solids.slice(i*6+3,i*6+6))})
}
add('Ground_and_foliage',street,0,quads)
add('Street_trees',wood,0,branches,indices)
boxes.push({name:'Road',center:[-30,-.177,0],size:[96,.23,15.8]})
for(const side of [-1,1])boxes.push({name:'Sidewalk_'+side,center:[-30,-.113,side*10.1],size:[96,.22,4.4]})
fs.writeFileSync('output/collision.json',JSON.stringify({units:'metres',up:'Y',boxes},null,2))
const io=new NodeIO()
const glb=await io.writeBinary(doc)
const report=await validateBytes(glb,{maxIssues:25})
fs.writeFileSync('output/validation.json',JSON.stringify(report,null,2))
console.log('Validation',report.issues.numErrors,'errors',report.issues.numWarnings,'warnings')
assert.equal(report.issues.numErrors,0)
fs.writeFileSync('output/ThirdStreet.glb',glb)
