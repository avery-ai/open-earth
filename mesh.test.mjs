import {test} from 'node:test'
import assert from 'node:assert/strict'
import {readFileSync} from 'node:fs'
import {roofMesh} from './roof-core.mjs'
import {exportBuildings} from './mesh.mjs'

test('only the exposed portion of a shared wall remains at a T junction',()=>{
  const values=[
    0,0,10,4, 0,0, 4,0, 4,4, 0,4,
    0,0,6,4, 4,0, 6,0, 6,2, 4,2,
    0,0,10,4, 4,2, 6,2, 6,4, 4,4
  ]
  const {walls,triangles,worst}=roofMesh(values)
  assert.equal(worst,0)
  assert.equal(triangles.length,6)
  const shared=walls.filter(([a,b])=>values[a]===4 && values[b]===4)
  assert.equal(shared.length,1)
  const [a,b,lo,hi]=shared[0]
  assert.deepEqual([values[a+1],values[b+1],values[lo],values[hi]],[0,2,6,10])
})
test('Brooklyn export has valid face indices and upward facing roofs',()=>{
  const read=path=>JSON.parse(readFileSync(path))
  const features=read('data/osm.geojson').features,parts=read('data/roofs.json')
  for(const id of Object.keys(parts))assert(features.some(f=>f.id===id && f.properties.kind==='building'))
  const {obj,buildings,roofs,walls}=exportBuildings(features,parts)
  assert.equal(buildings,features.filter(f=>f.properties.kind==='building').length)
  assert(roofs>0 && walls>0)
  const points=[null]
  let group,faces=0
  for(const line of obj.split('\n')){
    const [type,...fields]=line.split(' ')
    if(type==='v')points.push(fields.map(Number))
    if(type==='g')group=fields[0]
    if(type!=='f')continue
    faces++
    const corners=fields.map(i=>points[i])
    assert(corners.every(p=>p?.length===3 && p.every(Number.isFinite)))
    assert.equal(new Set(fields).size,fields.length)
    if(group==='roofs'){
      const [[x,,z],[u,,v],[a,,b]]=corners
      assert((v-z)*(a-x)-(u-x)*(b-z)>0)
    }
  }
  assert.equal(faces,roofs+walls)
})
