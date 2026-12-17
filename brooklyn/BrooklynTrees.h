#pragma once
// Third Street, Park Slope. Preserve the measured tree bed positions and
// trunk diameters from cities.gd. Species and seasonal states are interpretive.
// https://nycgovparks.org/sub_your_park/trees_greenstreets/treescount/index.php
#include "Geometry.h"
namespace OpenEarth {
struct BrooklynTrees {
 struct Vertex {V4 p,n,param;};
 std::vector<V4> origins;
 unsigned seed=230398;
 float clock=-1,round=-1,steam=-1,pace[3]{};
 int page=-1;
 static constexpr V3 U={.771246f,0,-.636537f},V={.636537f,0,.771246f},Y={0,1,0};
 static constexpr float tau=6.2831853f;
 static V3 radial(float angle){return U*cosf(angle)+V*sinf(angle);}
 static V3 at(float x,float z){return U*x+V*z;}
 float range(float a,float b){
  seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;
  return a+(b-a)*float(seed>>8)*(1.f/16777216);
 }
 struct Panel {std::vector<Vertex> wood,leaves;std::vector<unsigned> order;};
 // A continuous irregular profile, with basal buttresses, helical bark
 // ridges and a narrowing radial profile out to the dormant winter twigs.
 void limb(Panel& m,V3 from,V3 to,float r,float end,int species,int sides,int sections){
  V3 axis=simd_normalize(to-from);
  V3 right=simd_normalize(simd_cross(axis,fabsf(axis.y)>.94f?U:Y)),side=simd_cross(axis,right);
  V3 lean=(right*range(-.63f,.63f)+side*range(-.5f,.5f))*r;
  float phase=range(-3,3),variation=range(.58f,1.f),span=simd_length(to-from);
  for(int j=0;j<=sections;j++){
   float t=float(j)/sections;
   V3 p=from+t*(to-from)+lean*(4*t*(1-t));
   float flare=sections>=8?expf(-t*span*3.9f):0.f;
   for(int k=0;k<=sides;k++){
    float a=tau*k/sides,w=5*a+phase+t*.73f;
    V3 normal=right*cosf(a)+side*sinf(a);
    float flute=.62f*sinf(w)+.24f*cosf(9*a+1.26f*t)+.14f*sinf(17*a-t);
    float size=(r+(end-r)*t)*(1.f+.82f*flare+flute*(.091f+.52f*flare));
    V3 n=simd_normalize(normal+axis*((r-end)/span+.49f*flare));
    unsigned i=unsigned(m.wood.size()),stride=sides+1;
    m.wood.push_back({vec4(p+normal*size,0),vec4(n,species),{a*r,t*span,variation,phase}});
    if(k&&j)m.order.insert(m.order.end(),{i-stride-1,i-stride,i,i-stride-1,i,i-1});
   }
  }
 }
 struct Span{unsigned site,index,end,leaf,limit;};
 std::vector<Span> spans;
 unsigned source=0;
 bool (*hidden)(const void*,unsigned)=nullptr;
 const void* siteContext=nullptr;
 bool (*allowSite)(const void*,float,float,float)=nullptr;
 void tree(Panel& m,float u,float v,float diameter,int species){
  // Retain the seeded sequence for every later limb and crown, even
  // when this entire tree has to be removed from a street or crossing.
  auto woodStart=m.wood.size(),indexStart=m.order.size(),leafStart=m.leaves.size(),tipStart=origins.size();
  if(allowSite&&u<11&&v< -8&&v> -9)v=-9.3f;
  V3 root=at(u,v);
  int lod=fabsf(u)<18?0:fabsf(u)<35?1:2;
  float r=std::clamp(diameter*.0127f,.069f,.43f);
  float size=.65f+r*1.55f;
  float height=range(2.58f,3.31f)+size*.74f;
  float twist=range(0,tau);
  V3 base=root-Y*.063f;
  V3 crotch=root+Y*height+radial(twist)*range(.11f,.46f);
  limb(m,base,crotch,r,r*.74f,species,lod==0?28:12,lod==0?14:8);
  if(lod<2){
   for(int j=0;j<7;j++){
    V3 d=radial(twist+j*.898f+range(-.26f,.26f));
    V3 toe=base+d*std::min(.64f,r*range(1.7f,3.4f))+Y*.092f;
    limb(m,base+Y*r*1.41f,toe,r*.58f,r*.27f,species,7,2);
    limb(m,toe,base+d*.73f,r*.27f,.019f,species,6,2);
   }
  }
  float hue=species==0?range(.18f,.58f):species==1?range(.42f,.84f):range(.67f,.88f);
  int leaders=lod==2?5:8;
  for(int i=0;i<leaders;i++){
   float a=twist+2.39996f*i+range(-.31f,.31f),tier=float(i)/(leaders-1);
   V3 d=radial(a);
   V3 origin=crotch+(base-crotch)*(.27f*(1-tier));
   V3 fork=origin+size*(Y*(range(.92f,1.76f)+tier)+d*(1.27f-.86f*tier));
   V3 tip=fork+size*(Y*(range(.36f,1.13f)+1.96f*tier)+radial(a+range(-.63f,.53f))*(1.57f-.97f*tier));
   float diameterA=r*range(.39f,.59f)*(1.f-.32f*tier);
   limb(m,origin,fork,diameterA,diameterA*.65f,species,lod?6:10,lod?2:4);
   limb(m,fork,tip,diameterA*.68f,.024f,species,lod?5:8,lod?2:4);
   int branches=lod==2?3:5;
   for(int b=0;b<branches;b++){
    float angle=a+.84f*b+range(-.28f,.28f);
    float blend=float(b)/(branches-1);
    V3 p=fork+(tip-fork)*blend;
    V3 reach=radial(angle)*range(.88f,1.83f);
    V3 elbow=p+(reach*.46f+Y*range(-.21f,.67f))*size;
    V3 end=elbow+(reach*.56f+Y*range(-.84f,1.14f))*size;
    end.y=std::max(2.94f,end.y);
    float width=.024f+.14f*r*(1.f-blend);
    limb(m,p,elbow,width,width*.68f,species,5,lod?1:2);
    limb(m,elbow,end,width*.76f,.009f,species,4,lod?1:2);
    int shoots=lod==2?2:lod?3:5;
    float tint=hue+range(-.21f,.22f);
    for(int k=0;k<shoots;k++){
     V3 start=elbow+(end-elbow)*(float(k)/(shoots-1));
     V3 lateral=radial(angle+2.4f*k+range(-.43f,.43f));
     V3 apex=start+(lateral*range(.34f,.95f)+Y*range(-.64f,.83f))*size;
     apex.y=std::max(2.44f,apex.y);
     if(!lod&&fabsf(simd_dot(apex,V))<(v>0?7.86f:6.89f)&&apex.y<7.15f)
      origins.push_back(vec4(apex,species));
     if(lod<2)limb(m,start,apex,.014f,.0028f,species,3,1);
     float radius=lod==2?.85f:lod?.66f:.47f;
     int leafCount=lod==2?10:lod?16:24;
     for(int t=0;t<leafCount;t++){
      float f=range(.03f,1),turn=range(0,tau);
      V3 pos=start+(apex-start)*f;
      float distance=radius*sqrtf(range(.03f,1));
      pos+=radial(turn)*distance+Y*range(-radius,radius)*.67f;
      float length=range(.117f,.246f)*(lod==2?2.36f:lod?1.57f:1.f);
      float color=std::clamp(tint+range(-.14f,.16f)+.046f*(pos.y-5),0.f,1.f);
      m.leaves.push_back({vec4(pos,1),{turn+range(-.54f,.54f),range(-1.27f,1.22f),length,float(species)},
            {color,range(0,tau),.48f+.39f*f+.19f*distance,range(-1.54f,1.54f)}});
     }
    }
   }
  }
  unsigned id=source++;
  if(allowSite&&!allowSite(siteContext,u,v,std::max(.53f,2.45f*r))){
   m.wood.resize(woodStart);m.order.resize(indexStart);m.leaves.resize(leafStart);origins.resize(tipStart);
  }else spans.push_back({id,unsigned(indexStart),unsigned(m.order.size()),unsigned(leafStart),unsigned(m.leaves.size())});
 }
 void grove(Panel& m){
  // Along-street metres, transverse metres, diameter in inches, species.
  // London plane, maple and ginkgo are common NYC street trees.
  struct Site{float u,v,dbh;int kind;};
  constexpr Site beds[]={
   {-34.6,9.62,23,0},{23.1,9.72,16,2},{15.2,9.72,23,0},{-43.1,9.62,8,2},
   {55.7,9.72,18,1},{-62.6,9.62,5,1},{-16.4,9.62,24,1},{36.2,9.72,24,0},
   {2.7,9.72,18,0},{-49.4,9.62,16,0},{-55.2,9.62,14,1},{-8.4,9.62,9,2},
   {-23.9,9.62,14,0},{4.1,-8.32,17,1},{-42.4,-11.22,16,2},{23.6,-8.22,24,0},
   {-8.7,-8.32,22,0},{66.3,-11.02,18,1},{11.7,-11.12,34,0},{-39.5,-8.32,3,2},
   {-3.5,-8.32,14,2},{-30.6,-8.32,30,0},{-47.5,-8.42,14,0},{-56.7,-8.42,27,1},
   {-15.4,-8.32,13,1},{47.7,-8.22,1,1},{30.9,-11.12,9,1},{-24.9,-8.32,14,0}};
  m.wood.reserve(110000);m.order.reserve(345000);m.leaves.reserve(65000);
  for(auto treeSite:beds)if(treeSite.u<11)tree(m,treeSite.u,treeSite.v,treeSite.dbh,treeSite.kind);
 }
};
}
