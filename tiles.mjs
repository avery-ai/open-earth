import fs from 'node:fs'
import {pipeline} from 'node:stream/promises'
import {gzipSync} from 'node:zlib'
import parse from 'osm-pbf-parser'
import {classify,meters} from './classify.mjs'
import assert from 'node:assert/strict'
const [input,out='docs/tiles']=process.argv.slice(2)
assert(input,'Provide a New York .osm.pbf extract')
const read=file=>JSON.parse(fs.readFileSync(file))
const nodes=new Map(),tiles=new Map(),counts={},zones=[]
for(const {boroname:name,the_geom:g} of read('data/boundaries.json')){
 assert(['Brooklyn','Manhattan'].includes(name))
 counts[name]={}
 // Latitude buckets avoid intersecting a way with the entire coastline.
 const rows=new Map()
 for(const poly of g.coordinates)for(const ring of poly)for(let i=1;i<ring.length;i++){
   const [x,y]=ring[i-1],[u,v]=ring[i]
   if(y===v)continue
   for(let j=Math.floor(Math.min(y,v)*1000);j<=Math.floor(Math.max(y,v)*1000);j++){
     if(!rows.has(j))rows.set(j,[])
     rows.get(j).push([x,y,u,v])
   }
 }
 zones.push({name,rows})
}
function borough(x,y){
 for(const {name,rows} of zones){
   let inside=false
   for(const [a,b,c,d] of rows.get(Math.floor(y*1000))??[])
     if((b>y)!=(d>y)&&x<a+(c-a)*(y-b)/(d-b))inside=!inside
   if(inside)return name
 }
}
function collect(id,kind,name,h,p){
 let west=180,south=90,east=-180,north=-90
 for(const [x,y] of p){
   west=Math.min(x,west);east=Math.max(x,east);south=Math.min(y,south);north=Math.max(y,north)
 }
 const x=(west+east)/2,y=(south+north)/2
 const zone=borough(x,y)
 if(!zone)return
 const key=Math.floor(x*100)+'_'+Math.floor(y*100)
 if(!tiles.has(key))tiles.set(key,{bounds:[west,south,east,north],features:[]})
 const {bounds:b,features}=tiles.get(key)
 b[0]=Math.min(west,b[0]);b[1]=Math.min(south,b[1]);b[2]=Math.max(east,b[2]);b[3]=Math.max(north,b[3])
 features.push([id,kind,name,h,p,zone])
 counts[zone][kind]=(counts[zone][kind]||0)+1
}
// Join the outer ways of park relations as in the Brooklyn map builder.
// Leave incomplete chains, islands and holes for a separate review.
const outlines=new Map()
const parks=new Set()
function park(id,t,members){
  if(t.type!=='multipolygon'||t.leisure!=='park'||!t.name||parks.has(t.name))return
  const pieces=members.filter(m=>m.type==='way'&&m.role==='outer').map(m=>outlines.get(m.id))
  if(!pieces.length||pieces.some(p=>!p))return
  let loop=pieces.pop().slice()
  while(pieces.length){
    const edge=loop.at(-1)
    const i=pieces.findIndex(p=>p[0]===edge||p.at(-1)===edge)
    if(i<0)return
    let q=pieces.splice(i,1)[0]
    if(q[0]!==edge)q=q.slice().reverse()
    loop.push(...q.slice(1))
  }
  if(loop.length>=4&&loop[0]===loop.at(-1))collect('relation/'+id,'park',t.name,0,loop.map(i=>nodes.get(i)))
}
await pipeline(fs.createReadStream(input),parse(),async function(batches){
 for await(const batch of batches)for(const {type,id,lat,lon,refs,members,tags:t} of batch){
  if(type==='node'){
    if(lon>=-74.07&&lon<=-73.82&&lat>=40.54&&lat<=40.9)nodes.set(id,[+lon.toFixed(7),+lat.toFixed(7)])
    continue
  }
  if(type==='relation'){park(id,t,members);continue}
  if(type!=='way')continue
  if(!t.building&&refs.length>1&&refs.every(i=>nodes.has(i)))outlines.set(id,refs)
  const kind=classify(t)
  if(!kind||refs.length<2||!nodes.has(refs[0]))continue
  if((kind==='building'||kind==='park')&&(refs.length<4||refs[0]!==refs.at(-1)))continue
  const p=refs.map(i=>nodes.get(i))
  if(kind==='park'&&p.every(Boolean))parks.add(t.name)
  if(p.every(Boolean))collect('way/'+id,kind,t.name||'',kind==='building'?meters(t):0,p)
 }
})
for(const f of read('data/trees.geojson').features)collect(f.id,'tree',f.properties.name,f.properties.height,[f.geometry.coordinates])
fs.mkdirSync(out,{recursive:true})
const manifest={counts,tiles:[]}
for(const [key,{bounds,features}] of tiles){
 fs.writeFileSync(out+'/'+key+'.gz',gzipSync(JSON.stringify(features)))
 manifest.tiles.push({key,bounds,count:features.length})
}
fs.writeFileSync(out+'/index.json',JSON.stringify(manifest))
console.log(counts,tiles.size)
