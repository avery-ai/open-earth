import fs from 'node:fs'
import path from 'node:path'
const copy=(src,dest)=>{
 fs.mkdirSync(path.dirname(dest),{recursive:true})
 fs.copyFileSync(src,dest)
}
for(const part of ['LICENSE','build/three.module.js','build/three.core.js','examples/jsm/controls/OrbitControls.js','examples/jsm/loaders/GLTFLoader.js','examples/jsm/utils/BufferGeometryUtils.js','examples/jsm/utils/SkeletonUtils.js'])copy('node_modules/three/'+part,'docs/three/'+part)
for(const file of ['index.html','brooklyn/load.js','output/ThirdStreet.glb','output/collision.json','output/validation.json'])copy(file,'docs/'+file)
fs.writeFileSync('docs/street.html',fs.readFileSync('example.html','utf8').replaceAll('./node_modules/three/','./three/'))
