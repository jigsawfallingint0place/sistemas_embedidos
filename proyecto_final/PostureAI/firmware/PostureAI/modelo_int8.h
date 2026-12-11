#pragma once
#include <stdint.h>
#include <math.h>
static const int8_t W[3][3]={{-64,43,-68},{-63,-20,116},{127,-24,-49}};
static const int32_t B[3]={-298,110,188};
static inline int8_t quant(float x){int v=(int)roundf(x*64.0f);return (int8_t)(v<-128?-128:v>127?127:v);}
static inline int infer(const float f[3]){int8_t q[3]={quant(f[0]),quant(f[1]),quant(f[2])};int best=0;int32_t high=INT32_MIN;for(int c=0;c<3;c++){int32_t score=B[c];for(int j=0;j<3;j++)score+=(int32_t)W[c][j]*q[j];if(score>high){high=score;best=c;}}return best;}
