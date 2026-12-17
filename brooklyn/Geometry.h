#pragma once
#include <cmath>
#include <algorithm>
#include <vector>
#include <cstdint>
namespace OpenEarth {
struct V3 {
 float x,y,z;
 constexpr V3 operator+(V3 v)const{return {x+v.x,y+v.y,z+v.z};}
 constexpr V3 operator-(V3 v)const{return {x-v.x,y-v.y,z-v.z};}
 constexpr V3 operator-()const{return {-x,-y,-z};}
 constexpr V3 operator*(V3 v)const{return {x*v.x,y*v.y,z*v.z};}
 constexpr V3 operator*(float s)const{return {x*s,y*s,z*s};}
 constexpr V3 operator/(float s)const{return {x/s,y/s,z/s};}
 V3& operator+=(V3 v){return *this=*this+v;}
 V3& operator-=(V3 v){return *this=*this-v;}
};
struct V4{float x,y,z,w;};
inline V3 operator*(float f,V3 v){return v*f;}
inline V4 vec4(V3 v,float w){return {v.x,v.y,v.z,w};}
inline V3 simd_cross(V3 a,V3 b){return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
inline float simd_dot(V3 a,V3 b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline float simd_length_squared(V3 v){return simd_dot(v,v);}
inline float simd_length(V3 v){return std::sqrt(simd_dot(v,v));}
inline V3 simd_normalize(V3 v){const float n=simd_length(v);return n>0?v/n:V3{};}
}
