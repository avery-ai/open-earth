import { readFileSync, writeFileSync } from 'node:fs'
import { dirname, resolve } from 'node:path'
import { pathToFileURL } from 'node:url'
import assert from 'node:assert/strict'

const read = file => JSON.parse(readFileSync(file))
function checkGeometry({type,coordinates:c}){
  const point = p => assert(Array.isArray(p) && p.length>=2 && p.every(Number.isFinite) && Math.abs(p[0])<=180 && Math.abs(p[1])<=90,'Invalid longitude or latitude')
  const line = l => {assert(Array.isArray(l) && l.length>=2); l.forEach(point)}
  const polygon = rings => {
    assert(rings.length)
    for(const ring of rings){
      line(ring)
      assert(ring.length>=4)
      assert.deepEqual(ring[0],ring.at(-1),'Unclosed ring')
    }
  }
  const many = fn => a => {assert(a.length); a.forEach(fn)}
  const check = new Map(Object.entries({Point:point,LineString:line,Polygon:polygon,MultiPoint:many(point),MultiLineString:many(line),MultiPolygon:many(polygon)}))
  assert(check.has(type),'Unsupported geometry '+type)
  check.get(type)(c)
}
export function combine(layers){
  const map = new Map(), sources=[]
  for(const {data,...meta} of layers){
    assert(meta.source && meta.license && meta.url,'Missing source details')
    assert(data.type==='FeatureCollection' && Array.isArray(data.features))
    sources.push(meta)
    for(const feature of data.features){
      const {id,geometry,properties:p} = feature
      assert(feature.type==='Feature' && typeof id==='string' && id.trim(),'Expected a stable string ID')
      const old = map.get(id)
      if(old){
        assert(['replace','remove','update'].includes(p.action),'Duplicate ID '+id)
        if(p.action==='remove'){map.delete(id);continue}
      }else assert(!p.action,'Unknown override target '+id)
      const update = p.action==='update'
      const value = update ? old.geometry : geometry
      if(update) assert(geometry===null,'Use replace to change geometry')
      checkGeometry(value)
      const props={...(update?old.properties:{}),...p,id,source:meta.source}
      delete props.action
      if(old) props.previousSources=[...(old.properties.previousSources??[]),old.properties.source]
      assert(typeof props.kind==='string' && props.kind)
      assert(props.height==null || (Number.isFinite(props.height) && props.height>=0),'Invalid height for '+id)
      map.set(id,{type:'Feature',id,geometry:value,properties:props})
    }
  }
  return {type:'FeatureCollection',sources,features:[...map.values()]}
}
if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href){
  const file=resolve(process.argv[2]??'layers.json')
  const world=combine(read(file).map(m=>({...m,data:read(resolve(dirname(file),m.file))})))
  const json=JSON.stringify(world)
  writeFileSync('world.geojson',json)
  console.log(Object.fromEntries(Object.entries(Object.groupBy(world.features,f=>f.properties.kind)).map(([k,v])=>[k,v.length])))
}
