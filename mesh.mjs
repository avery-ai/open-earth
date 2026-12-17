// Export a reviewed neighborhood in metres, Y up, with separate roof and wall groups.
import {readFileSync,writeFileSync} from 'node:fs'
import {pathToFileURL} from 'node:url'
import assert from 'node:assert/strict'
import {roofMesh} from './roof-core.mjs'
const read=path=>JSON.parse(readFileSync(path,'utf8'))
export const project=([lon,lat])=>[(lon+73.9738386)*84550-15.18,(40.6682342-lat)*111075-9.68]

export function exportBuildings(features,sections={},toLocal=project){
  const values=[], ids=[]
  for(const {id,properties:p,geometry:g} of features){
    if(p.kind!=='building')continue
    assert(g.type==='Polygon' && g.coordinates.length===1,'Expected a simple footprint for '+id)
    assert(/^way\/[0-9]+$/.test(id),'Expected an OSM way ID')
    const row=ids.push(id)-1
    const parts=sections[id]??[{height:p.height,ring:g.coordinates[0].slice(0,-1).map(toLocal)}]
    for(const {height,ring} of parts)values.push(row,0,height,ring.length,...ring.flat())
  }
  const {slots,triangles,walls}=roofMesh(values)
  const lines=['# Open Earth | metres | X east, Y up, Z south','# © OpenStreetMap contributors | ODbL 1.0']
  let count=0
  for(const [row,t0,t1,w0,w1] of slots){
    lines.push('o '+ids[row].replace('/','_'))
    const cache=new Map()
    function vertex(point,height){
      const v=[values[point],height?values[height]:0,values[point+1]].join(' ')
      if(!cache.has(v)){lines.push('v '+v);cache.set(v,++count)}
      return cache.get(v)
    }
    lines.push('g roofs')
    for(const [a,b,c,y] of triangles.slice(t0,t1)){
      // Earcut faces positive in XZ. Reverse them for upward normals.
      lines.push('f '+[a,c,b].map(i=>vertex(i,y)).join(' '))
    }
    lines.push('g walls')
    for(const [a,b,lo,hi] of walls.slice(w0,w1)){
      lines.push('f '+[vertex(a,lo),vertex(a,hi),vertex(b,hi),vertex(b,lo)].join(' '))
    }
  }
  return {obj:lines.join('\n')+'\n',buildings:ids.length,roofs:triangles.length,walls:walls.length}
}
if(process.argv[1] && import.meta.url===pathToFileURL(process.argv[1]).href){
  const {obj,...stats}=exportBuildings(read('data/osm.geojson').features,read('data/roofs.json'))
  writeFileSync('brooklyn.obj',obj)
  console.log(stats)
}
