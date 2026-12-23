#pragma once
#include "GameTypes.h"
#include <algorithm>
#include <cmath>

namespace MBA { namespace Math {
inline Vec2 Add(Vec2 a, Vec2 b) { return {a.x+b.x, a.y+b.y}; }
inline Vec2 Sub(Vec2 a, Vec2 b) { return {a.x-b.x, a.y-b.y}; }
inline Vec2 Scale(Vec2 a, float s) { return {a.x*s, a.y*s}; }
inline float Dot(Vec2 a, Vec2 b) { return a.x*b.x+a.y*b.y; }
inline float Length(Vec2 v) { return std::sqrt(Dot(v,v)); }
inline float Dist(Vec2 a, Vec2 b) { return Length(Sub(a,b)); }
inline Vec2 Unit(Vec2 v) { float n=Length(v); return n>0.0001f ? Scale(v,1/n) : Vec2{}; }
inline float Clamp(float x,float lo,float hi) { return (std::max)(lo,(std::min)(x,hi)); }
inline void Move(Vec2& p, Vec2 v, float dt) { p=Add(p,Scale(v,dt)); }
inline void Bound(Vec2& p,float r) { p.x=Clamp(p.x,r,MapW-r); p.y=Clamp(p.y,r,MapH-r); }
inline Vec2 Rotate(Vec2 v,float a) { float c=std::cos(a),s=std::sin(a); return {c*v.x-s*v.y,s*v.x+c*v.y}; }
// Earliest intersection of a segment and a circle. Return -1 on miss.
inline float SegmentHit(Vec2 a,Vec2 b,Vec2 center,float radius) {
    Vec2 d=Sub(b,a), f=Sub(a,center);
    float c=Dot(f,f)-radius*radius;
    if(c<=0) return 0;
    float aa=Dot(d,d); if(aa<1e-8f) return -1;
    float bb=Dot(f,d), disc=bb*bb-aa*c;
    if(disc<0) return -1;
    float t=(-bb-std::sqrt(disc))/aa;
    return t>=0 && t<=1 ? t : -1;
}
}}
