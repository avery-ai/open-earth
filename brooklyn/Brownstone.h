#pragma once
// Third Street, Brooklyn. The irregular lot boundaries below follow the
// stage 6 data from OpenStreetMap contributors (ODbL 1.0).
// https://www.openstreetmap.org/copyright
#include "Geometry.h"
namespace OpenEarth {
struct Brownstone {
 struct Point {V4 p,n,uv;};
 std::vector<Point> points;
 std::vector<unsigned> tris;
 unsigned count=0,seed=7631,lotEnd[29]{},lotCount=0;
 enum {Stone,Ashlar,Brick,Iron,Sash,Pane,Door,Brass,Lamp,Carving,Slate,Leaf,Tread};
 static constexpr V3 X={1,0,0},Y={0,1,0},Z={0,0,1};
 static constexpr int black=0x242523,gold=0xd3984f;
 V3 base,U,W;
 int stone,trim,sash,cap,paint;
 bool near,medium;
 // Keep the planting variation independent of the original lot sequence.
 unsigned gardenSeed=0;
 float sample(){gardenSeed=1664525u*gardenSeed+1013904223u;return float(gardenSeed>>8)/16777216.f;}
 int lot=0;
 struct Collider {float x,y,z,width,height,depth;};
 std::vector<Collider> solids;
 void bush(V3 center,V3 radius,int count,int hue,bool bloom){
  // Short sprays with paired, tapered leaves at different stages
  // of autumn colour. The stem meets the soil inside the planter.
  constexpr int foliage[]={0x455731,0x5a6329,0x713822,0x344b30,0x7e772d};
  for(int i=0;i<count;i++){
   float a=2.3999632f*i+sample()*.41f;
   float r=sqrtf(sample()),y=(1.f-.69f*r*r)*(.83f+.34f*sample());
   V3 dir=X*cosf(a)+Z*sinf(a),side=simd_cross(dir,Y);
   V3 spot=center+radius*(r*dir+y*Y);
   V3 stalk=center+dir*.041f;
   V3 end=spot+Y*.039f;
   quad(stalk-X*.006f,stalk+X*.006f,end+X*.004f,end-X*.004f,0x574029,21);
   for(int j=0;j<4;j++){
    V3 at=spot-(spot-stalk)*(.096f*j);
    float s=(j&1)?1.f:-1.f;
    V3 out=dir*(.061f+sample()*.064f)+side*(s*.066f)+Y*(.106f-.17f*sample());
    V3 d=side*.035f+Y*(.014f*s);
    int dye=foliage[(hue+(sample()>.71f))%5];
    quad(at,at+out*.47f+d,at+out,at+out*.53f-d,dye,21);
   }
   if(bloom&&sample()<.36f){
    int petal=hue%2?0xf1bb74:0xb64436;
    for(int j=0;j<3;j++){
     V3 w=X*(.041f*cosf(a+j*1.047f))+Y*(.041f*sinf(a+j*1.047f));
     V3 d=simd_cross(w,Z)*.42f;
     quad(end-w,end+d,end+w,end-d,petal,21);
    }
   }
  }
 }
 void fixtures(V3 p,float w,float h,bool garden){
  if(!near||garden)return;
  float choice=sample();
  V3 sill=p-Y*(.5f*h+.019f);
  if(p.y<5&&choice<.38f){
   int glaze=lot%3==0?0x774330:lot%3==1?0x33463c:0x41362b;
   box(sill+Z*.482f,w+.062f,.213f,.314f,glaze);
   box(sill+Y*.094f+Z*.493f,w+.103f,.047f,.333f,glaze);
   for(int i=-1;i<=1;i++)bush(sill+Y*.11f+X*(w*.304f*i)+Z*.353f,
       V3{w*.207f,.17f+.133f*sample(),.15f},23,(lot+5+i)%5,true);
  }else if(p.y>5&&p.y<9.4f&&choice<.21f){
   V3 unit=sill+Y*.222f+Z*.439f;
   box(unit,.719f,.429f,.398f,0xc2bcaa,Iron);
   box(unit+Z*.008f,.656f,.358f,.019f,0x323737,Iron);
   for(int j=-4;j<=4;j++)box(unit+Y*(.037f*j)+Z*.03f,.654f,.019f,.048f,0x9a9990,Iron);
   for(float x:{-.257f,.257f})rod(unit+X*x-Y*.243f,unit+X*x-Y*.586f-Z*.405f,.029f,.024f);
  }else if(p.y<5&&lot%4==1&&w>.74f){
   // Sloping fabric canopy with a shallow scalloped hem.
   V3 top=p+Y*(.5f*h+.087f)+Z*.282f,lip=top-Y*.408f+Z*.627f;
   int canvas=lot%3==1?0x394c41:0x673831;
   for(int i=0;i<9;i++){
    float l=(w+.316f)*(i/9.f-.5f),r=(w+.316f)*((i+1)/9.f-.5f),m=(l+r)*.5f;
    int col=i%2?canvas:0xc9b393;
    quad(lip+X*l,lip+X*r,top+X*r,top+X*l,col,Sash);
    V3 mid=lip+X*m;
    quad(lip+X*l-Y*.077f,mid-Y*.141f,mid,lip+X*l,col,Sash);
    quad(mid-Y*.141f,lip+X*r-Y*.077f,lip+X*r,mid,col,Sash);
   }
   for(float j:{-1.f,1.f}){
    V3 edge=lip+X*(j*(w*.5f+.122f));
    rod(edge-Y*.026f,edge-Z*.694f-Y*.307f,.016f,.021f);
   }
  }
 }
 float rand01(){seed^=seed<<13;seed^=seed>>17;seed^=seed<<5;return float(seed>>8)/16777216.f;}
 V3 turn(V3 v){return U*v.x+Y*v.y+W*v.z;}
 void quad(V3 a,V3 b,V3 c,V3 e,int color,int k){
  V3 n=simd_cross(b-a,e-a);
  if(simd_length_squared(n)<1.e-13f)return;
  n=turn(simd_normalize(n));
  // Cull concealed trim faces only. The far rear elevation faces the garden.
  if(!park&&simd_dot(n,W)<-.97f&&a.z<.12f&&a.z>-10.f)return;
  unsigned j=unsigned(points.size());
  float w=simd_length(b-a),h=simd_length(e-a);
  auto emit=[&](V3 v,float u,float t){
   points.push_back({vec4(base+turn(v),k),vec4(n,color),{u,t,w,h}});
  };
  emit(a,0,0);emit(b,w,0);emit(c,w,h);emit(e,0,h);
  tris.insert(tris.end(),{j,j+1,j+2,j,j+2,j+3});
 }
 void panel(V3 p,float w,float h,int col,int k){
  V3 a=p-X*(w*.5f)-Y*(h*.5f);
  quad(a,a+X*w,a+X*w+Y*h,a+Y*h,col,k);
 }
 // Dimensions in metres. The origin of each molding is its front face.
 void box(V3 p,float w,float h,float dep,int col,int k=Stone){
  panel(p,w,h,col,k);
  if(dep<=.002f||(!near&&dep<.049f))return;
  V3 a=p-X*(w*.5f)-Y*(h*.5f),b=a+X*w,c=b+Y*h,e=a+Y*h,d=Z*dep;
  if(near||dep>.13f||dep>w){
   quad(a-d,a,e,e-d,col,k);quad(b,b-d,c-d,c,col,k);
  }
  if(p.y<4.f)quad(e,c,c-d,e-d,col,k);
  if(p.y>1.f)quad(a-d,b-d,b,a,col,k);
 }
 void rod(V3 a,V3 b,float ra,float rb,int col=black,int k=Iron,int sides=5){
  V3 dir=simd_normalize(b-a),u=simd_normalize(simd_cross(dir,fabsf(dir.y)>.91f?Z:Y)),v=simd_cross(dir,u),p=u;
  for(int j=1;j<=sides;j++){
   float t=6.2831853f*j/sides;
   V3 q=u*cosf(t)+v*sinf(t);
   quad(a+p*ra,a+q*ra,b+q*rb,b+p*rb,col,k);p=q;
  }
 }
 void arch(V3 p,float radius,float h,float thickness,float depth,int col,int pieces){
  for(int j=0;j<pieces;j++){
   float l=3.14159265f*(j+.011f)/pieces,r=3.14159265f*(j+.989f)/pieces;
   V3 a=X*cosf(l),b=Y*sinf(l),c=X*cosf(r),d=Y*sinf(r);
   float key=(j==pieces/2?1.26f:1.f);
   V3 z=Z*(key-1.f)*.12f;
   V3 s=p+z+a*radius+b*h,t=p+z+c*radius+d*h;
   V3 u=s+(a+b)*thickness*key,v=t+(c+d)*thickness*key;
   quad(s,u,v,t,col,Carving);
   quad(s,t,t-Z*depth,s-Z*depth,col,Stone);
   quad(v,u,u-Z*depth,v-Z*depth,col,Stone);
   if(near)quad(s-Z*depth,s,u,u-Z*depth,col,Stone);
  }
 }
 void lamp(V3 p){
  box(p,.103f,.29f,.24f,black,Iron);
  p+=Z*.11f;
  rod(p-Y*.115f,p+Y*.135f,.082f,.119f,0xffcc8a,Lamp,6);
  rod(p+Y*.135f,p+Y*.235f,.154f,.014f);
  rod(p-Y*.188f,p-Y*.115f,.019f,.102f);
  if(near)for(float j:{-1.f,1.f}){
   V3 d=X*j*.067f+Z*.066f;
   rod(p+d-Y*.126f,p+d*1.32f+Y*.138f,.012f,.011f);
  }
 }
 void entry(float x,float landing){
  V3 p={x,landing,.012f};
  box(p+Y*1.23f,1.55f,2.46f,.021f,0x1d1511);
  for(float j:{-1.f,1.f}){
   V3 a=p+X*(j*.346f)+Z*.04f;
   box(a+Y*1.12f,.678f,2.23f,.037f,paint,Door);
   panel(a+Y*1.518f+Z*.008f,.431f,1.124f,0x483020,Pane);
   if(medium){
    for(float s:{-1.f,1.f}){
     box(a+Y*1.518f+Z*.041f+X*(s*.233f),.043f,1.218f,.043f,paint,Door);
     box(a+Y*(1.518f+s*.581f)+Z*.04f,.431f,.049f,.04f,paint,Door);
     box(a+Y*(.496f+s*.16f)+Z*.036f,.447f,.261f,.036f,paint,Carving);
    }
    box(a-X*(j*.26f)+Y*.924f+Z*.046f,.071f,.247f,.041f,gold,Brass);
    rod(a-X*(j*.26f)+Y*.94f,a-X*(j*.26f)+Y*.94f+Z*.103f,.024f,.052f,gold,Brass,8);
   }
   V3 b=p+X*(j*.83f)+Z*.25f;
   box(b+Y*1.233f,.216f,2.466f,.29f,trim);
   if(medium){
    rod(b+Y*.27f,b+Y*2.21f,.097f,.078f,stone,Stone,9);
    for(float y:{.146f,2.328f}){
     box(b+Y*y+Z*.113f,.293f,.224f,.39f,trim,Carving);
     box(b+Y*(y+.121f)+Z*.141f,.335f,.042f,.427f,stone);
    }
    lamp(b+Y*1.762f+Z*.049f);
   }
  }
  V3 c=p+Y*2.427f;
  panel(c,.138e1f,.362f,0x59422d,Pane);
  box(c-Y*.164f+Z*.106f,1.49f,.073f,.114f,paint,Door);
  for(int n=0;n<12;n++){
   float l=n*.26179939f,r=l+.26179939f;
   V3 a=c+X*.735f*cosf(l)+Y*.48f*sinf(l),b=c+X*.735f*cosf(r)+Y*.48f*sinf(r);
   quad(c,a,b,(c+b)*.5f,0x32251c,Door);
   if(near&&n%2==1)rod(c+Z*.069f,b+Z*.069f,.018f,.021f,paint,Door);
  }
  arch(c+Z*.258f,.712f,.458f,.244f,.263f,trim,11);
  if(near)arch(c+Z*.344f,.938f,.674f,.045f,.154f,stone,13);
 }
 void window(V3 p,float w,float h,bool garden,bool curve){
  // Projecting returns shade the recessed double hung sashes.
  panel(p+Z*.009f,w+.186f,h+.161f,0x211c1b,Stone);
  panel(p+Z*.031f,w,h,0x896451,Pane);
  box(p+Z*.108f,w+.038f,.061f,.078f,sash,Sash);
  if(medium)box(p+Z*.077f,.028f,h,.045f,sash,Sash);
  for(float j:{-1.f,1.f}){
   box(p+X*(j*(w*.5f+.024f))+Z*.098f,.061f,h+.056f,.084f,sash,Sash);
   if(medium){
    box(p+Y*(j*(h*.5f+.015f))+Z*.079f,w,.057f,.05f,sash,Sash);
    box(p+X*(j*(w*.5f+.135f))+Z*.194f,.131f,h+.175f,.203f,trim);
   }
   if(near)box(p+X*(j*(w*.5f+.175f))+Z*.22f,.031f,h+.153f,.029f,stone);
  }
  V3 sill=p-Y*(h*.5f+.114f);
  box(sill+Z*.327f,w+.47f,.122f,.33f,trim);
  if(medium)box(sill+Z*.349f+Y*.061f,w+.50f,.043f,.354f,stone);
  V3 lintel=p+Y*(h*.5f+.119f);
  box(lintel+Z*.213f,w+.425f,.144f,.221f,trim,Carving);
  if(curve&&medium){
   arch(lintel+Z*.282f,w*.5f+.081f,.123f,.113f,.29f,stone,9);
  }else if(medium){
   box(lintel+Z*.298f+Y*.09f,w+.523f,.077f,.304f,stone);
   if(near)for(float j:{-1.f,1.f})box(lintel+X*(j*(w*.5f+.137f))+Z*.272f-Y*.089f,.157f,.212f,.121f,trim,Carving);
  }
  fixtures(p,w,h,garden);
  if(garden&&medium){
   for(int t=-3;t<=3;t++)box(p+Z*.191f+X*(t*w*.151f),.028f,h+.12f,.041f,black,Iron);
   box(p+Z*.208f-Y*.24f,w+.164f,.043f,.039f,black,Iron);
  }
 }
 void stoop(float x,float h,float fence,float width,bool carved){
  float run=.296f,depth=.86f,h0=(h+.036f)*.1f;
  box({x,.5f*h,depth},1.93f,h+.04f,depth+.05f,stone,Ashlar);
  for(int j=1;j<=10;j++){
   float y=h-j*h0,z=depth+run*j;
   box({x,y*.5f-.023f,z},1.89f,y+.051f,run+.003f,stone);
   box({x,y+.024f,z+.041f},1.904f,.059f,run+.041f,trim,Tread);
  }
  for(float s:{-1.f,1.f}){
   V3 a={x+s*.867f,h+.866f,depth},b={a.x,.834f,depth+10*run};
   int col=carved?trim:black,m=carved?Stone:Iron;
   float rad=carved?.096f:.045f;
   rod(a,b,rad,rad,col,m,7);
   rod(a,a-Z*.769f,rad,rad,col,m);
   if(medium){
    rod(a-Y*.666f,b-Y*.666f,rad*.69f,rad*.69f,col,m);
    for(int j=-3;j<20;j++){
     V3 p=a+(b-a)*(.05f*j);
     if(j<0)p.y=a.y;
     float r=carved?.047f:.017f;
     rod(p-Y*.842f,p,r,r,col,m);
     if(near&&j%2==0){
      rod(p-Y*.615f,p-Y*.444f,r*1.29f,r*1.98f,col,m);
      rod(p-Y*.444f,p-Y*.233f,r*1.98f,r*.94f,col,m);
     }
    }
   }
   for(V3 top:{a,b}){
    float thick=carved?.337f:.23f;
    box(top-Y*.376f+Z*(thick*.5f),thick,1.063f,thick,trim,Carving);
    box(top+Y*.151f+Z*(thick*.68f),thick*1.36f,.087f,thick*1.36f,stone);
    rod(top+Y*.19f,top+Y*.271f,thick*.63f,thick*.31f,col,m,8);
    rod(top+Y*.266f,top+Y*.37f,thick*.31f,.006f,col,m,8);
    if(near){
     box(top-Y*.73f+Z*(thick*.585f),thick*1.17f,.12f,thick*1.17f,trim);
     box(top-Y*.068f+Z*(thick*.553f),thick*1.106f,.038f,thick*1.106f,trim);
     V3 boss=top-Y*.237f+Z*(thick*.495f);
     rod(boss,boss+Z*.031f,thick*.287f,thick*.223f,carved?stone:black,m,9);
     rod(boss+Z*.031f,boss+Z*.062f,thick*.223f,.001f,carved?trim:gold,carved?Stone:Brass,9);
    }
   }
  }
  float l=x+1.126f,r=width*.5f-.032f,mid=(r+l)*.5f;
  box({mid,.093f,fence},r-l,.269f,.3f,stone,Ashlar);
  box({mid,.234f,fence+.031f},r-l,.061f,.36f,trim);
  for(float y:{.347f,.92f,1.026f})box({mid,y,fence-.118f},r-l,.035f,.048f,black,Iron);
  int bars=int((r-l)*6.4f);
  for(int j=0;j<=bars;j++){
   float u=l+(r-l)*j/bars;
   box({u,.651f,fence-.131f},j%6?.024f:.052f,.87f,.036f,black,Iron);
   if(medium){
    V3 p={u,1.061f,fence-.147f};
    rod(p,p+Y*.104f,.038f,.001f);
    if(j%6==0)box(p-Y*.17f+Z*.043f,.091f,.064f,.084f,black,Iron);
   }
  }
  // Wrought ovals and collars are brazed to the adjacent pickets.
  if(near){
   for(int j=0;j<bars;j++){
    float span=(r-l)/bars;
    V3 center={l+span*(j+.5f),.706f,fence-.145f};
    float radius=span*.485f;
    float h=carved?.117f:.181f;
    auto edge=[&](float a,float d){
     return center+X*((radius+d)*cosf(a))+Y*((h+d)*sinf(a))+Z*.019f;
    };
    for(int k=0;k<10;k++){
     float u=k*.62831853f,v=u+.62831853f;
     quad(edge(u,-.009f),edge(u,.009f),edge(v,.009f),edge(v,-.009f),black,Iron);
    }
    if(j%2)box(center-X*(span*.5f)+Z*.029f,.062f,.049f,.063f,cap,Iron);
   }
   for(float pos:{l,r}){
    V3 p={pos,.146f,fence-.156f};
    box(p+Z*.157f,.298f,.379f,.313f,stone,Carving);
    box(p+Y*.205f+Z*.181f,.347f,.064f,.362f,trim);
    rod(p+Y*.245f,p+Y*1.014f,.069f,.056f,black,Iron,7);
    rod(p+Y*.96f,p+Y*1.048f,.096f,.092f,black,Iron,7);
    rod(p+Y*1.048f,p+Y*1.211f,.093f,.002f,black,Iron,7);
   }
  }
  if(near)for(int i=0;i<4;i++){
   float t=(i+.47f)/4.f;
   V3 spot={l+.31f+(r-l-.62f)*t,.12f,fence-.63f-.48f*sample()};
   bush(spot,V3{.401f,.89f+.57f*sample(),.399f},63,(lot+i/2)%5,false);
  }
  if(near)for(int i=0;i<3;i++){
   V3 p={l+.5f+(r-l-1.f)*i*.5f,.014f,fence-1.12f-rand01()};
   rod(p,p+Y*.47f,.168f,.251f,0x894832,Stone,9);
   rod(p+Y*.408f,p+Y*.49f,.26f,.26f,0xa86747,Stone,9);
   for(int j=0;j<28;j++){
    float a=j*2.4f;
    V3 b=p+Y*.452f,dir=X*cosf(a)+Z*sinf(a);
    V3 t=b+dir*(.09f+rand01()*.32f)+Y*(.12f+rand01()*.48f),d=simd_cross(dir,Y)*.067f;
    V3 c=(t+b)*.5f+Y*.098f;
    quad(b,c+d,t,c-d,j%3==0?0x637934:0x344922,Leaf);
    if(j%4==0)quad(t-X*.038f,t-Y*.034f,t+X*.038f,t+Y*.058f,i?0xf7b8ae:0xe98c3e,Leaf);
   }
  }
 }
 void house(float a,float b,float dist,float h,int style,float side){
  float u=(a+b)*.5f,w=b-a;
  U=V3{.771246f,0,-.636537f}*side;W=V3{.636537f,0,.771246f}*side;
  base=U*(u*side)-W*dist;
  lot=int(2*(a+80)+side*13);
  gardenSeed=76323u*unsigned(lot+1);
  near=fabsf(u)<26;medium=fabsf(u)<44;
  constexpr int rock[]={0x925c46,0xa46f56,0x865240,0xb99e7e,0x9a503b,0x785140};
  constexpr int ledge[]={0x744534,0x845343,0x794336,0xd4b697,0xc39c76,0x643c2e};
  constexpr int enamel[]={0x345147,0x55291c,0x672521,0x253033,0x7a4632,0x2d3543};
  stone=rock[style];trim=ledge[style];cap=style%2?0x413934:trim;
  paint=enamel[int(rand01()*6)];sash=rand01()<.51f?0x312c28:0xdacdb6;
  int material=style==4?Brick:Ashlar;
  // Align both rear walls with the collision model and close the open roof.
  float rear=32.f-dist;
  solids.push_back({u,h*.5f,-side*(dist+rear*.5f),w,h,rear});
  box({0,h*.5f-.086f,0},w,h+.172f,rear,stone,material);
  V3 a0={-w*.5f,h,0},b0={w*.5f,h,0},back=Z*rear;
  quad(a0,b0,b0-back,a0-back,0x665e57,Slate);
  quad(b0-back-Y*(h+.2f),a0-back-Y*(h+.2f),a0-back,b0-back,style%2?0x894837:0x98523f,Brick);
  box({0,h+.057f,-rear+.24f},w,.124f,.259f,0x68574c,Slate);
  float fs=dist-12.22f;
  box({0,-.121f,fs+.08f},w,.166f,fs+.08f,0x69645d,Slate);
  float door=-w*.5f+1.203f,y=1.773f+rand01()*.19f;
  entry(door,y);stoop(door,y,fs,w,style==1||style==3);
  int n=h>14.1f?4:3;
  float rise=(h-y-.36f)/n;
  bool bay=style==1||style==2||style==3;
  float mid=1.061f,bw=w-2.61f;
  for(int j=-1;j<n;j++){
   bool lower=j==-1;
   float level=lower?.837f:y+rise*(j+.51f);
   float size=lower?1.061f:rise*(j==0?.664f:.589f);
   if(j>0)window({door,level,0},1.219f,size,false,style<=2&&j==1);
   if(!bay){
    for(float s:{-1.f,1.f})window({mid+s*bw*.253f,level,0},bw*.315f,size,lower,j==0);
   }
  }
  if(bay){
   // Three facets share a continuous projecting belt course.
   V3 root=base,A=U,D=W;
   float center=bw*.447f,d=(bw-center)*.5f,depth=.765f,l=hypotf(d,depth);
   for(int j=-1;j<2;j++){
    float span=j?l:center;
    U=j?(A*d-D*(depth*j))/l:A;W=simd_cross(U,Y);
    base=root+A*(mid+j*(center+d)*.5f)+D*(j?.5f:1.f)*depth;
    panel(Y*(h*.5f),span,h,stone,material);
    for(int k=-1;k<n;k++){
     bool lower=k==-1;
     float level=lower?.837f:y+rise*(k+.51f);
     float size=lower?1.06f:rise*(k==0?.641f:.576f);
     window({0,level,0},span-.446f,size,lower,false);
     if(!lower){
      float floor=y+rise*k;
      box({0,floor,.111f},span+.097f,.173f,.124f,trim,Carving);
      box({0,floor+.109f,.148f},span+.128f,.056f,.157f,stone);
     }
    }
    box({0,h-.174f,.167f},span+.15f,.355f,.175f,cap);
    if(j==0){
     V3 top=Y*h;
     quad(top-X*center*.5f,top+X*center*.5f,top+X*bw*.5f-Z*depth,top-X*bw*.5f-Z*depth,cap,Iron);
    }
   }
   U=A;W=D;base=root;
  }
  box({0,h-.464f,.151f},w,.182f,.156f,cap);
  box({0,h-.171f,.413f},w,.179f,.421f,cap);
  box({0,h-.052f,.493f},w,.097f,.51f,trim);
  int brackets=9+lot%5;
  for(int j=0;j<brackets;j++){
   float x=w*((j+.5f)/brackets-.5f);
   box({x,h-.352f,.29f},.142f,.409f,.31f,cap,Carving);
   if(medium)box({x,h-.302f,.392f},.189f,.106f,.258f,trim);
  }
  rod({-w*.5f+.073f,0,.119f},{-w*.5f+.073f,h-.3f,.119f},.064f,.064f,cap,Iron,7);
  if(medium)for(float k=.35f;k<h-.5f;k+=2.78f)box({-w*.5f+.073f,k,.206f},.164f,.053f,.223f,black,Iron);
  box({-1.14f,h+.407f,-2.41f},.974f,1.112f,1.103f,0x844737,Brick);
 }
 bool park=false;
 void generate(){
  points.reserve(370000);tris.reserve(555000);
  struct Lot{float start,d,h;int style;};
  Lot north[]={{-76,17,12,0},{-70,17,12,0},{-65,17,12,1},{-59,17,12,4},{-54,17,12,2},{-48.7,17,12,1},{-43,17,12,5},{-36.9,17,13,2},{-30.9,17,13,1},{-24.8,17.1,12,0},{-18.4,17.1,12.3,3},{-12.45,17.1,14.5,4},{-6.3,17.1,11.5,1},{-.35,17.1,11.4,2},{5.75,17.1,11.7,0},{11.85,17.1,11.6,1},{18.05,17.1,11.1,0},{24.1,17,11.5,4},{30.2,17,11.3,3},{36.1,17,12,3},{42,17,12,1},{48,17,12,0},{54,17,13,5},{60,17,13,5},{66,17,13,4},{72,17,13,4},{78,0,0,0}};
  Lot south[]={{-78,17,12,0},{-72,16,13,1},{-65.5,16,13,1},{-58.8,17,16,3},{-52,17,16,2},{-45.4,17,13,1},{-38.9,16.4,12.7,4},{-32.5,16.3,16,5},{-25.8,16.3,15.7,1},{-19.9,16.3,13.2,3},{-13.8,16.8,12.9,1},{-7.2,16.8,13.1,0},{-1.25,16.7,13,1},{5.1,16.7,12.9,5},{11.6,16.7,13.4,2},{17.6,16.6,13.4,4},{23.8,16.6,12.7,4},{30.1,16.5,13.4,1},{36.6,16.5,13.4,3},{42.7,16.5,12.9,1},{49,17,13,5},{55,17,12,0},{61,17,12,1},{67,17,12,4},{73,17,12,0},{79,0,0,0}};
  for(auto row:{north,south})for(auto p=row;p->d;p++){
   if(p->start>11.f)continue;
   house(p->start,p[1].start,p->d,p->h,p->style,row==north?1.f:-1.f);
   if(lotCount<29)lotEnd[lotCount++]=unsigned(tris.size());
  }
 }
};
}
