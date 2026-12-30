#pragma once
typedef unsigned char u8; typedef signed char i8; typedef short i16; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long long u64;
#define FSQRT __builtin_sqrtf
static inline float fexp(float x){ if(x>40)x=40; if(x<-40)x=-40; float t=x*1.4426950409f; int i=(int)(t<0?t-0.5f:t+0.5f); float f=(t-i)*0.69314718056f; float r=1+f*(1+f*(0.5f+f*(0.16666667f+f*(0.041666667f+f*0.0083333333f)))); union{int i;float f;}u; u.i=(i+127)<<23; return r*u.f; }
static inline float flog(float x){ union{float f;int i;}u; u.f=x; int e=((u.i>>23)&255)-127; u.i=(u.i&0x7fffff)|0x3f800000; float m=u.f; if(m>1.4142135f){m*=0.5f;e++;} float s=(m-1)/(m+1),z=s*s; return e*0.69314718056f+2*s*(1+z*(0.33333333f+z*(0.2f+z*(0.14285714f+z*0.11111111f)))); }
