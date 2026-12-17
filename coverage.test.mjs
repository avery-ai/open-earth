import {test} from 'node:test'
import assert from 'node:assert/strict'
import fs from 'node:fs'
import {gunzipSync} from 'node:zlib'
const read=file=>JSON.parse(fs.readFileSync(file))
test('recount every tile, check coordinates, uniqueness and named landmarks',()=>{
 const {counts,tiles}=read('docs/tiles/index.json'),actual={Brooklyn:{},Manhattan:{}},ids=new Set()
 const pins=new Map([
 ['way/34633854',['Manhattan','Empire State Building']],
 ['way/713565776',['Manhattan','One World Trade Center']],
 ['way/22899302',['Manhattan','Washington Square Park']],
 ['way/20512138',['Brooklyn','Fort Greene Park']],
 ['relation/9760157',['Brooklyn','Prospect Park']],
 ['way/1432069915',['Brooklyn','Brooklyn Museum']]])
 for(const {key,count} of tiles){
  const rows=JSON.parse(gunzipSync(fs.readFileSync('docs/tiles/'+key+'.gz')))
  assert.equal(rows.length,count)
  for(const [id,k,n,h,p,zone] of rows){
   assert(!ids.has(id),id);ids.add(id)
   assert(Object.hasOwn(actual,zone));const a=actual[zone]
   a[k]=(a[k]||0)+1
   assert(p.every(([x,y])=>x>=-74.07&&x<=-73.82&&y>=40.54&&y<=40.9))
   if(pins.has(id)){assert.deepEqual([zone,n],pins.get(id));pins.delete(id)}
  }
 }
 assert.equal(pins.size,0)
 assert.deepEqual(actual,counts)
})
