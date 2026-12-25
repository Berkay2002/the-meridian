#pragma once
#include "mesh.h"

namespace cityworks {
struct Lantern {
 Mesh& m;V base;float r,rise,angle;int n; bool tall;
 V direction(float a){return X*cosf(a)+Z*sinf(a);}
 V at(float a,float u,float y){return base+direction(a)*(u*r)+Y*(y*rise);}
 void drum(float start,float end,float w,float top,U mat){
    m.drum(base+Y*(rise*start),rise*(end-start),r*w,r*top,mat,n*2,1,angle);
 }
 void beam(float a,float r0,float y0,float r1,float y1,float width,U mat){
    m.beam(at(a,r0,y0),at(a,r1,y1),width*r,mat);
 }
 void build(float tint,Dice dice){
    float saved=m.seed,step=2*PI/n;
    m.seed=.18f+.3f*tint;
    drum(0,.428f,.964f,.89f,SMOKEGLASS);
    drum(.067f,.086f,1.04f,1.035f,BASALT);
    drum(.084f,.09f,1.047f,1.047f,BRONZE);
    drum(.247f,.278f,1.f,.982f,LOUVRE);
    drum(.31f,.348f,.97f,1.128f,WEATHERED);
    drum(.347f,.373f,1.163f,1.164f,BASALT);
    drum(.373f,.382f,1.174f,1.173f,BRONZE);
    drum(.381f,.443f,1.013f,1.013f,CUPOLA_GLASS);
    drum(.441f,.47f,1.152f,1.137f,CUPOLA_COPPER);
    drum(.467f,.53f,1.111f,.936f,BASALT);
    drum(.529f,.782f,.873f,.517f,tall?SMOKEGLASS:LOUVRE);
    drum(.769f,.814f,.546f,.487f,WEATHERED);
    if(tall){
       drum(.751f,.956f,.384f,.357f,GLASS);
       for(int k=0;k<4;k++){
          float q=.817f+.038f*k;
          drum(q,q+.012f,.483f-k*.022f,.47f-k*.022f,k%2?BRONZE:CLADDING);
       }
       drum(.95f,.986f,.41f,.254f,BASALT);
       drum(.981f,1.f,.257f,.249f,LOUVRE);
    }else{
       drum(.81f,.907f,.427f,.41f,SMOKEGLASS);
       drum(.901f,.921f,.511f,.513f,BRONZE);
       drum(.918f,.989f,.492f,.25f,CUPOLA_COPPER);
       drum(.983f,1,.26f,.26f,LOUVRE);
    }
    for(int j=0;j<n;j++){
       float q=angle+j*step;
       bool pier=(j%3==0);
       m.seed=.21f+.58f*dice();
       beam(q,.976f,0,1.012f,.36f,pier?.122f:.054f,pier?CLADDING:WEATHERED);
       beam(q,pier?1.043f:1.04f,.017f,1.059f,.352f,.033f,pier?BRONZE:LOUVRE);
       beam(q,1.012f,.222f,1.127f,.359f,.045f,CUPOLA_COPPER);
       beam(q,1.087f,.362f,1.119f,.46f,.038f,BRONZE);
       for(int s:{-1,1}){
          V apex=at(q,1.109f,.38f),arm=at(q+s*step*.429f,1.098f,.453f);
          m.beam(apex,arm,r*.023f,WEATHERED);
          if(pier)m.beam(at(q+s*step*.226f,.961f,.04f),at(q+s*step*.32f,.907f,.319f),
                         .027f*r,CLADDING);
       }
       if(j%3!=1){
          m.beam(at(q+.206f*step,1.041f,.437f),at(q+.795f*step,1.041f,.437f),.011f*r,SERVICE_LENS);
          for(float b:{.22f,.78f})beam(q+b*step,1.041f,.437f,1.041f,.453f,.011f,INK);
       }
       V u=at(q,.911f,.488f),v0=at(q,.941f,.557f),w=at(q,.565f,.784f);
       V rib=cross(direction(q),Y)*((pier?.075f:.043f)*r);
       V cap=at(q,.388f,pier?(tall?.956f:.905f):.811f);
       U metal=pier?BASALT:BRONZE;
       m.quad(u-rib,u+rib,v0+rib,v0-rib,metal);
       m.quad(v0-rib,v0+rib,w+rib*.76f,w-rib*.76f,pier?CLADDING:WEATHERED);
       m.quad(w-rib*.76f,w+rib*.76f,cap+rib*.51f,cap-rib*.51f,metal);
       for(int s:{-1,1}){
          V wall=rib*float(s);
          V bottom=at(q,.74f,.553f),high=at(q,.38f,.769f);
          m.quad(u+wall,v0+wall,bottom+wall,u+wall*.67f,LOUVRE);
          m.quad(v0+wall,w+wall*.76f,high+wall*.76f,bottom+wall,INK);
          m.tri(w+wall*.76f,cap+wall*.51f,high+wall*.76f,LOUVRE);
       }
       if(pier){
          beam(q,.956f,.536f,.565f,.779f,.035f,CUPOLA_COPPER);
          if(tall){
             float height=.837f+.143f*dice();
             V a=at(q,.623f,.716f),b=at(q,.532f,height);
             m.tube(a,b,1.46f,.871f,WEATHERED,7);
             m.tube(b,b+Y*(.094f*rise),.656f,.221f,BRONZE,6);
             m.box(b,rgb(1.43f),CLADDING);
          }
       }else{
          m.beam(v0,w,r*.029f,BRONZE);
          if(!tall){
             V a=at(q,.418f,.889f);
             m.beam(at(q,.513f,.797f),a,r*.033f,CLADDING);
          }
       }
       for(int k=0;k<4;k++){
          float a=.559f+k*.047f,radius=.864f-.0667f*k;
          m.beam(at(q,radius,a),at(q+.5f*step,radius,a),.022f*r,WEATHERED);
          m.beam(at(q+.5f*step,radius,a),at(q+step,radius,a),.022f*r,WEATHERED);
       }
    }
    m.seed=saved;
 }
};
}
