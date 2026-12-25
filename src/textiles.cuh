#pragma once
#include "dye.h"

D V wool(float key,bool scarf){
 V dye=key<.105f?v(.034f,.039f,.055f):
       key<.20f?v(.046f,.082f,.114f):
       key<.29f?v(.113f,.057f,.042f):
       key<.37f?v(.071f,.118f,.099f):
       key<.46f?v(.266f,.063f,.026f):
       key<.56f?v(.17f,.182f,.174f):
       key<.66f?v(.292f,.183f,.078f):
       key<.78f?v(.29f,.253f,.196f):
       key<.87f?v(.151f,.056f,.062f):v(.086f,.073f,.09f);
 return dye*((scarf?1.38f:1)*(.89f+.21f*fract(key*19)));
}
D V textile(V n,V d,Face f,V& base,float& gloss){
 float seed=f.seed,inc=sat(-dot(n,d));
 float edge=powf(1-inc,3.f);
 if(f.mat==SCLERA){
    base=v(.213f,.19f,.164f);gloss=.18f;
 }else if(f.mat==IRIS){
    base=mix(v(.017f,.008f,.004f),v(.034f,.041f,.029f),seed);gloss=.179f;
 }else if(f.mat==LIP){
    base=mix(v(.077f,.025f,.019f),v(.334f,.142f,.094f),sqrtf(seed));gloss=.084f;
 }else{
    bool scarf=f.mat==KNIT,dyed=dye::packed(seed);
    int weave=dyed?dye::weave(seed):dye::CLOTHES;
    base=dyed?dye::colour(seed):wool(seed,scarf);
    if(weave==dye::PAPER){V glow=(base+v(.045f,.022f,.006f))*(.75f+1.3f*inc);base=base*.2f;gloss=.04f;return glow;}
    base=mix(base,rgb(dot(base,v(.27f,.61f,.12f))),dyed?.05f:scarf?.194f:.22f);
    float lint=sat(.47f+.58f*dot(n,unit(v(-.53f,.793f,-.21f))));
    V shine=mix(v(.42f,.529f,.657f),v(.81f,.54f,.33f),sat(.51f+n.x));
    base=base*(.747f+.24f*lint)+shine*(edge*(scarf?.079f:.046f));
    gloss=.031f+.053f*edge+(weave==dye::OILSKIN?.21f:weave==dye::SHELL?.29f:0);
    if(weave==dye::REFLEX)return base*(.05f+.33f*inc*inc);
 }
 return rgb(0);
}
D bool costume(U mat){
 return mat==SKIN||mat==HAIR||mat==BOOT||(mat>=SCLERA&&mat<=TRESS);
}
