import http from 'node:http'
import fs from 'node:fs'
import {resolve,sep,extname} from 'node:path'
const mime={'.js':'text/javascript','.html':'text/html','.glb':'model/gltf-binary','.json':'application/json'}
http.createServer((req,res)=>{
 const path=resolve('.'+new URL(req.url,'http://localhost').pathname)
 const file=path===resolve('.')?resolve('example.html'):path
 if(![resolve('example.html'),resolve('brooklyn/load.js'),resolve('output/ThirdStreet.glb'),resolve('output/collision.json')].includes(file)&&!file.startsWith(resolve('node_modules/three')+sep)){
  res.writeHead(404).end();return
 }
 res.setHeader('Content-Type',mime[extname(file)]||'application/octet-stream')
 fs.createReadStream(file).on('error',()=>res.writeHead(404).end()).pipe(res)
}).listen(48129,'127.0.0.1',()=>console.log('http://127.0.0.1:48129/'))
