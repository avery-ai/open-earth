#include "BrooklynTrees.h"
#include "Brownstone.h"
#include <fstream>
#include <stdexcept>
#include <iostream>
using namespace OpenEarth;
int main(int argc,char** argv){
 if(argc!=2)return 2;
 Brownstone row{};
 row.generate();
 if(row.lotCount!=29 || row.tris.size()!=row.points.size()/4*6)return 3;
 std::ofstream out(argv[1],std::ios::binary);
 static_assert(sizeof(Brownstone::Point)==48 && sizeof(unsigned)==4);
 out.write((const char*)row.lotEnd,sizeof(row.lotEnd));
 out.write((const char*)row.points.data(),row.points.size()*sizeof(Brownstone::Point));
 std::cout<<row.lotCount<<" lots, "<<row.tris.size()/3<<" triangles\n";
 // Convert branches and leaf instances into portable static geometry.
 BrooklynTrees trees;
 BrooklynTrees::Panel panel;
 trees.allowSite=[](const void*,float,float,float){return true;};
 trees.grove(panel);
 Brownstone street{};
 street.U=street.X;street.W=street.Z;street.park=true;street.near=true;
 const V3 U=trees.U,V=trees.V,Y=trees.Y;
 for(const auto& leaf:panel.leaves){
  V3 center={leaf.p.x,leaf.p.y,leaf.p.z};
  V3 axis=trees.radial(leaf.n.x);
  V3 x=axis*leaf.n.z*.40f;
  V3 y=(simd_cross(Y,axis)*cosf(leaf.n.y)+Y*sinf(leaf.n.y))*leaf.n.z*.62f;
  int tint=leaf.param.x<.33f?0x637135:leaf.param.x<.6f?0xb08e27:leaf.param.x<.8f?0xd7a538:0xc06126;
  street.quad(center-x,center-y,center+x,center+y,tint,11);
 }
 street.U=U;street.W=V;
 street.box({-30,-.177f,7.9f},96,.23f,15.8f,0xffffff,22);
 for(float side:{-1.f,1.f}){
  street.box({-30,-.113f,side*10.1f+2.2f},96,.22f,4.4f,0xffffff,23);
  street.box({-30,-.09f,side*8.f+.1f},96,.2f,.2f,0xcac5b9,23);
  street.box({-30,-.15f,side*33.f+1.f},96,.25f,2.f,0xffffff,24);
 }
 const unsigned counts[]={unsigned(street.points.size()),unsigned(panel.wood.size()),unsigned(panel.order.size())};
 out.write((const char*)counts,sizeof(counts));
 out.write((const char*)street.points.data(),street.points.size()*sizeof(Brownstone::Point));
 out.write((const char*)panel.wood.data(),panel.wood.size()*sizeof(BrooklynTrees::Vertex));
 out.write((const char*)panel.order.data(),panel.order.size()*sizeof(unsigned));
 for(const auto& s:row.solids)out.write((const char*)&s,sizeof(s));
 return out.good()?0:4;
}
