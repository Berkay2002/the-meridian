#pragma once
#include "../src/world.h"
#include <cstdio>
#include <stdexcept>

inline V readFrom(V normal,V at){
 V side=canyon::compass(normal);
 bool away=side.x!=0?side.x*at.x>0:side.z>0;
 return away?-side:side;
}
inline int wholeSigns(const Mesh& m){
 int count=0;float worst=0;
 for(size_t i=0;i+1<m.faces.size();i++){
   const Face& f=m.faces[i];
   if(f.mat!=CANYON_SIGN||m.faces[i+1].mat!=CANYON_SIGN)continue;
   canyon::Sign s=canyon::sign(f.seed);
   if(s.hue>=trade::hues||(s.manner&3)>canyon::PAINTED)throw std::runtime_error("A sign asks for a look that nobody paints");
   if(s.manner&canyon::PICTURE&&s.key>=script::pictures)throw std::runtime_error("A sign asks for an unknown picture");
   V out=readFrom(f.normal,m.vertices[3*i]);
   for(int k=0;k<3;k++){
     V p=m.vertices[3*i+k];
     float a=canyon::along(p,out)/canyon::glyphWide(s.size,s.manner)-s.shift/32.f,b=p.y/canyon::glyph(s.size)-s.lift/32.f;
     worst=fmaxf(worst,fmaxf(fabsf(a-roundf(a)),fabsf(b-roundf(b))));
   }
   count++;i++;
 }
 printf("%d written signs, letters at most %.1f%% off their plates\n",count,100*worst);
 if(!count)throw std::runtime_error("No sign carries the script of the city");
 if(worst>.035f)throw std::runtime_error("A sign cuts through its letters");
 return count;
}
