import {GLTFLoader} from 'three/addons/loaders/GLTFLoader.js'

// Use a shared origin for visual meshes and your engine's static physics bodies.
export async function addBrooklyn(scene, base, addStaticBox = () => {}) {
  const [asset,collision]=await Promise.all([
    new GLTFLoader().loadAsync(base+'ThirdStreet.glb'),
    fetch(base+'collision.json').then(r=>{if(!r.ok)throw Error('Missing collision data');return r.json()})
  ])
  for(const {name,center,size} of collision.boxes)addStaticBox(name,center,size)
  scene.add(asset.scene)
  return asset.scene
}
