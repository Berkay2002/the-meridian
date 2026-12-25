#pragma once
#include "colonnade.h"
#include "halo.h"

void meridian(Mesh& m,V p){
 m.seed=.76f;
 m.drum(p,3900,530,320,SMOKEGLASS,96);
 for(int i=0;i<36;i++){
   float phi=2*PI*i/36;
   V f=X*cosf(phi)+Z*sinf(phi),u=cross(f,Y);
   V a=p+f*528,b=p+f*362+Y*3030;
   m.seed=.21f+.293f*rnd(i*31);
   m.beam(a,b,i%3?31:64,i%3?BASALT:BRONZE);
   for(int s:{-1,1}){
     float w=i%3?13:29;
     m.beam(a+u*(s*w)+f*w,b+u*(s*w)+f*w,6,CLADDING);
   }
   if(i%3==0){
      m.beam(b+f*16,p+Y*3300+f*369,31,BRONZE);
      m.beam(a+f*32,b+f*32,17,SMOKEGLASS);
      for(int j=0;j<14;j++){
        V t=mix(a,b,(j+.62f)/14)+f*44;
        m.box(t,v(33,8,35),CLADDING);
      }
   }
 }
 for(int level=0;level<10;level++){
    float y=2025+level*111.f,r=530-y*(210.f/3900.f);
    m.drum(p+Y*y,13,r+19,r+20,BASALT,72);
    m.drum(p+Y*(y+13),4,r+24,r+24,BRONZE,72);
 }
 for(int j=0;j<2;j++){
   float y=2068+498*j,r=530-y*(210.f/3900.f);
   constexpr int panels=36;
   auto at=[&](float k,float height,float depth){return p+crown::polar(2*PI*k/panels)*(r+depth)+Y*height;};
   m.seed=.41f;
   m.drum(p+Y*(y-8),8,r+36,r+47,CROWN_STONE,72);
   m.drum(p+Y*y,5,r+49,r+49,CROWN_COPPER,72);
   m.seed=(y+5)/crown::seedMetres;
   crown::skin(m,p+Y*(y+5),p+Y*(y+58),r+22,r+22,1,CROWN_PUBLIC,72);
   m.seed=.47f;
   m.drum(p+Y*(y+58),9,r+40,r+45,CROWN_STONE,72);
   m.drum(p+Y*(y-83),8,r+37,r+37,CROWN_STONE,72);
   crown::skin(m,p+Y*(y-76),p+Y*(y-6),r+16,r+16,1,CROWN_BAFFLE,72);
   for(int k=0;k<panels;k++){
     bool up=k&1;
     m.beam(at(k,up?y-76:y-8,33),at(k+1.f,up?y-8:y-76,33),14,CROWN_STONE);
     m.beam(at(k,up?y-89:y-24,36),at(k,up?y-62:y+4,36),25,CROWN_COPPER);
     m.beam(at(k+.5f,y+5,37),at(k+.5f,y+58,37),k%3?8.f:15.f,k%3?CROWN_STONE:CROWN_COPPER);
     m.beam(at(k,y+55,33),at(k+1.f,y+55,33),4,CROWN_LENS);
   }
 }
 skyport::build(m,p);
 m.seed=.76f;
 m.drum(p+Y*3900,1120,320,174,SMOKEGLASS,48);
 colonnade::build(m,p);
 crown::Halo{m,p}.build();
 crown::build(m,p);
}
