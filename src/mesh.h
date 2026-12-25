#pragma once
#include "shared.h"
#include <vector>
#include <stdexcept>
#include <cmath>

struct Dice{
 U s;float operator()(){return rnd(++s);}
 int choose(int n){return int(n*(*this)());}
};
inline const V Y=v(0,1,0),X=v(1,0,0),Z=v(0,0,1);

struct Mesh{
 std::vector<V> vertices;
 std::vector<Face> faces;
 std::vector<CornerNormals> smoothing;
 std::vector<VehiclePaint> paint;
 std::vector<PortraitPose> portraits;
 float seed=.5f;
 void tri(V a,V b,V c,U mat){
   vertices.insert(vertices.end(),{a,b,c});
   faces.push_back({unit(cross(b-a,c-a)),mat,seed});
 }
 void smoothTri(V a,V b,V c,U mat,V na,V nb,V nc){
   tri(a,b,c,mat);
   smoothing.push_back({na,nb,nc});
   faces.back().smooth=U(smoothing.size());
 }
 void quad(V a,V b,V c,V d,U mat){tri(a,b,c,mat);tri(c,d,a,mat);}
 void panel(V o,V x,V y,U m){quad(o-x-y,o+x-y,o+x+y,o-x+y,m);}
 void box(V o,V size,U mat,float angle=0){
   V x=v(cosf(angle),0,-sinf(angle))*(size.x*.5f),y=v(0,size.y*.5f,0),z=v(sinf(angle),0,cosf(angle))*(size.z*.5f);
   panel(o+x,y,z,mat);panel(o-x,z,y,mat);panel(o+y,z,x,mat);panel(o-y,x,z,mat);panel(o+z,x,y,mat);panel(o-z,y,x,mat);
 }
 void beam(V a,V b,float w,U mat){
   V d=unit(b-a),x=unit(cross(d,fabsf(d.y)<.98f?v(0,1,0):v(1,0,0)))*(w*.5f),y=cross(d,x),o=(a+b)*.5f,z=(b-a)*.5f;
   panel(o+x,y,z,mat);panel(o-x,z,y,mat);panel(o+y,z,x,mat);panel(o-y,x,z,mat);panel(a,y,x,mat);panel(b,x,y,mat);
 }
 void tube(V a,V b,float r,float end,U mat,int steps=10){
   V d=unit(b-a),x=unit(cross(d,fabsf(d.y)<.98f?Y:X)),y=cross(d,x);
   V last=x;
   for(int k=1;k<=steps;k++){
     float angle=k*(2*PI/steps);
     V f=(k==steps)?x:x*cosf(angle)+y*sinf(angle);
     quad(a+last*r,a+f*r,b+f*end,b+last*end,mat);
     tri(a,a+f*r,a+last*r,mat);tri(b,b+last*end,b+f*end,mat);
     last=f;
   }
 }
 void drum(V base,float h,float r,float top,U m,int n=12,float ratio=1,float angle=0){
   auto ring=[&](int i){float a=angle+2*PI*i/n;return v(cosf(a),0,ratio*sinf(a));};
   V end=base+v(0,h,0);
   for(int i=0;i<n;i++){
     V a=ring(i),b=ring(i+1);
     quad(base+a*r,end+a*top,end+b*top,base+b*r,m);
     tri(end,end+b*top,end+a*top,m);tri(base,base+a*r,base+b*r,m);
   }
 }
 void globe(V centre,float radius,U mat,int n){
   auto point=[&](int j,int i){
     double a=3.14159265358979*j/n,b=3.14159265358979*i/n;
     if(mat==CITY)a=a*a/3.14159265358979;
     double x=sin(a)*cos(b),y=cos(a),z=sin(a)*sin(b),r=radius;
     return v(float(centre.x+r*x),float(centre.y+r*y),float(centre.z+r*z));
   };
   for(int j=0;j<n;j++)for(int i=0;i<2*n;i++)
     quad(point(j,i),point(j,i+1),point(j+1,i+1),point(j+1,i),mat);
 }
};

