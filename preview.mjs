import { readFileSync, writeFileSync } from 'node:fs'
import { combine } from './build.mjs'
const read = file => JSON.parse(readFileSync(file))
function dataset(path){
  return combine(read(path).map(layer=>({...layer,data:read(layer.file)})))
}
const brooklyn=dataset('layers.json'), manhattan=dataset('manhattan.json')
const bundle=JSON.stringify([brooklyn,manhattan]).replaceAll('<','\\u003c')
const html=readFileSync('index.html','utf8')
const marker='<script>'
if(!html.includes(marker)) throw new Error('Missing viewer entry point')
writeFileSync('preview.html',html.replace(marker,()=>marker+'\n;[globalThis.OPEN_EARTH,globalThis.OPEN_EARTH_MANHATTAN]='+bundle+';\n'))
console.log('Brooklyn',brooklyn.features.length,'Manhattan',manhattan.features.length)
