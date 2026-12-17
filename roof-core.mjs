// Shared Brooklyn map geometry. Each part is [lot, seed, height, pointCount, x0, z0, ...].
// Output refers to indexes in that array. Adjacent walls meet at the lower roof.
// Coordinates are east and south in metres, with height measured upwards.
import assert from 'node:assert/strict'
import earcut,{deviation} from 'earcut'

export function roofMesh(values){
  assert(values.every(Number.isFinite))
  const lots=new Map(), slots=[], triangles=[], walls=[]
  for(let i=0;i<values.length;){
   const [row,seed,h,n]=values.slice(i,i+4)
   assert(n>=3&&Number.isInteger(n)&&h>0&&i+4+2*n<=values.length)
   const ring=Array.from({length:n},(_,k)=>i+4+k*2)
   if(!lots.has(row))lots.set(row,[])
   lots.get(row).push({seed,h,y:i+2,ring})
   i+=4+2*n
  }
  const x=i=>values[i], z=i=>values[i+1]
  function fits(r,px,pz){
   let inside=false
   for(let k=0;k<r.length;k++){
    const a=r[k],b=r[(k+1)%r.length]
    if((z(a)>pz)!=(z(b)>pz)&&px<x(a)+(x(b)-x(a))*(pz-z(a))/(z(b)-z(a)))inside=!inside
   }
   return inside
  }
  let worst=0
  for(const [row,parts] of [...lots].sort((a,b)=>a[0]-b[0])){
   const first=triangles.length,start=walls.length
   const points=parts.flatMap(p=>p.ring)
   for(const {ring,h,y} of parts){
    const flat=ring.flatMap(i=>[x(i),z(i)]), idx=earcut(flat)
    const err=deviation(flat,[],2,idx)
    assert(idx.length&&err<1e-6)
    worst=Math.max(worst,err)
    for(let k=0;k<idx.length;k+=3)triangles.push([ring[idx[k]],ring[idx[k+1]],ring[idx[k+2]],y])
    const area=ring.reduce((s,a,k)=>{const b=ring[(k+1)%ring.length];return s+x(a)*z(b)-x(b)*z(a)},0)
    if(area<0)ring.reverse()
    for(let k=0;k<ring.length;k++){
     const a=ring[k],b=ring[(k+1)%ring.length],dx=x(b)-x(a),dz=z(b)-z(a),d=Math.hypot(dx,dz)
     if(d<.005)continue
     const u=dx/d,v=dz/d, along=i=>(x(i)-x(a))*u+(z(i)-z(a))*v
     const cuts=points.filter(i=>along(i)>.005&&along(i)<d-.005&&Math.abs((x(i)-x(a))*v-(z(i)-z(a))*u)<.004)
     const run=[a,...cuts.sort((i,j)=>along(i)-along(j)),b]
     for(let j=1;j<run.length;j++){
      const l=run[j-1],r=run[j]
      if(along(r)-along(l)<.005)continue
      const other=parts.find(p=>p.y!==y&&fits(p.ring,(x(l)+x(r))/2+.012*v,(z(l)+z(r))/2-.012*u))
      if(!other||h>other.h+.001)walls.push([l,r,other?.y??0,y])
     }
    }
   }
   slots.push([row,first,triangles.length,start,walls.length,parts.reduce((a,b)=>a.h>b.h?a:b).y])
  }
  assert(values.length<65536&&triangles.length<65536&&walls.length<65536&&slots.at(-1)[0]<65536)
  return {lots,slots,triangles,walls,worst}
}
