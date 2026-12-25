#pragma once
#include "shared.h"

namespace canyon {
enum Use{HOME,OFFICE,WORKSHOP,SHOP,STAIR,PLANT,HALLWAY,STORE};
enum Finish{LIME,SLATE,OCHRE,CHALK,RUSSET,SOOT,JADE,CREAM};
enum Hue{TUNGSTEN,GASLIGHT,DAYLIGHT,MERCURY};
FN float storey(U k){const float size[8]={3.6f,4.2f,4.8f,5.4f,6.3f,7.2f,9.f,12.6f};return size[k&7];}
FN float bay(U k){const float size[8]={2.1f,3.f,3.6f,4.2f,4.8f,6.f,7.2f,9.6f};return size[k&7];}
FN float glyph(U k){const float size[8]={.6f,.8f,1.1f,1.5f,2.f,2.6f,3.4f,4.6f};return size[k&7];}
struct Lattice{U storey,lift,bay,shift,use,hue,level;};
struct Skin{U storey,lift,palette,tone,grain,wet;};
FN float packed(U code){return code*(1.f/16777216);}
FN U unpacked(float seed){return U(seed*16777216.f);}
FN float pack(Lattice a){
 return packed(a.storey|a.lift<<3|a.bay<<8|a.shift<<11|a.use<<16|a.hue<<19|a.level<<21);
}
FN Lattice lattice(float seed){
 U c=unpacked(seed);
 return {c&7,c>>3&31,c>>8&7,c>>11&31,c>>16&7,c>>19&3,c>>21&7};
}
FN float pack(Skin a){return packed(a.storey|a.lift<<3|a.palette<<8|a.tone<<11|a.grain<<16|a.wet<<21);}
FN Skin skin(float seed){
 U c=unpacked(seed);
 return {c&7,c>>3&31,c>>8&7,c>>11&31,c>>16&31,c>>21&7};
}
enum Manner{TUBES,LIGHTBOX,PAINTED,PICTURE=4};
struct Sign{U size,lift,manner,shift,hue,key;};
constexpr float slim=.8f;
FN float pack(Sign a){return packed(a.size|a.lift<<3|a.manner<<8|a.shift<<11|a.hue<<16|a.key<<19);}
FN Sign sign(float seed){
 U c=unpacked(seed);
 return {c&7,c>>3&31,c>>8&7,c>>11&31,c>>16&7,c>>19&31};
}
FN float glyphWide(U size,U manner){return glyph(size)*(manner&PICTURE?1.f:slim);}
FN float ledge(float tint){return pack(Skin{0,0,U(tint<.5f?SLATE:LIME),U(12+14*tint),7,0});}
FN V compass(V n){
 float a=roundf(n.x*1.41421f),b=roundf(n.z*1.41421f);
 return a*b!=0?v(a*.70710678f,0,b*.70710678f):v(a,0,b);
}
FN float along(V p,V n){return p.x*n.z-p.z*n.x;}
FN float column(V p,V n,Lattice g){return along(p,n)/bay(g.bay)-g.shift/32.f;}
FN float floors(V p,Lattice g){return p.y/storey(g.storey)-g.lift/32.f;}
FN V lampHue(U hue){
 return hue==TUNGSTEN?v(1.f,.585f,.244f):hue==GASLIGHT?v(1.f,.421f,.128f):
        hue==DAYLIGHT?v(.83f,.89f,.78f):v(.41f,.81f,.91f);
}
FN bool surface(U m){return m>=CANYON_STONE&&m<=CANYON_LAMP;}
}
