import test from 'node:test'
import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {combine} from './build.mjs'
const read = file => JSON.parse(readFileSync(file))
const marker={type:'Feature',id:'local/1',properties:{name:'First',kind:'tree'},geometry:{type:'Point',coordinates:[-73.975,40.69]}}
const layer = f => ({source:'Test',url:'https://example.org',license:'CC0',data:{type:'FeatureCollection',features:[f]}})
const base=layer(marker)
const patch=(action,geometry=null)=>layer({...marker,properties:{...marker.properties,action,name:'New'},geometry})
test('edits survive a refreshed base without mutating it',()=>{
 const edited=combine([base,patch('update')]).features[0]
 assert.deepEqual(edited.geometry,marker.geometry)
 assert.equal(edited.properties.name,'New')
 assert.equal(marker.properties.name,'First')
 assert.equal(combine([base,patch('remove')]).features.length,0)
 const moved={type:'Point',coordinates:[-73,41]}
 assert.deepEqual(combine([base,patch('replace',moved)]).features[0].geometry,moved)
})
test('conflicts, missing targets, invalid coordinates and uncredited layers fail',()=>{
 assert.throws(()=>combine([base,base]),/Duplicate/)
 assert.throws(()=>combine([patch('update')]),/Unknown/)
 assert.throws(()=>combine([base,patch('replace',{type:'Point',coordinates:[1,94]})]),/longitude/)
 assert.throws(()=>combine([{...base,source:''}]),/source/)
})
for(const [file,name] of [['layers.json','Fort Greene Park'],['manhattan.json','Washington Square Park']])test(name,()=>{
 const layers=read(file).map(m=>({...m,data:read(m.file)}))
 const {features}=combine(layers)
 assert(features.some(f=>f.properties.kind==='park' && f.properties.name===name))
 for(const k of ['road','building','path'])assert(features.some(f=>f.properties.kind===k))
 if(file==='layers.json')assert(features.some(f=>f.properties.kind==='tree'))
})
