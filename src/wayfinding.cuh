#pragma once
#include "gate_track.h"
#include "letters.h"

namespace wayfinding {
D float stencil(int id,float x,float y,float scale){
 if(x<0||x>=5||y<0||y>=6)return 0;
 int shift=(5-int(y))*5+4-int(x);
 float lamp=(letter(id)>>shift)&1;
 float aperture=ease(.5f,.39f,fmaxf(fabsf(fract(x)-.5f),fabsf(fract(y)-.5f)));
 return lamp*mix(.827f,aperture,ease(.68f,.12f,scale));
}
D V display(V p,V n,float px,float shutter,V& base,float& gloss){
 int gate=int(roundf((p.z-departures::threshold)/5));
 float z=p.z-(departures::threshold+5.f*gate),h=p.y-1685.66f;
 float age=noise(p*v(23.4f,11.8f,1.34f));
 float film=noise(p*v(41,32,31));
 base=v(.017f,.029f,.034f)*(.52f+.753f*age);
 gloss=.201f+.167f*film;
 if(n.x>-.92f||fabsf(z)>1.37f||fabsf(h)>.234f)return rgb(0);
 float seconds=P.time+shutter/48.f;
 float open=gate?0:departures::opening(seconds);
 float lamp=gate?.494f:1.f;
 float arrow=fabsf(fabsf(h)+z-1.157f)<.039f&&fabsf(h)<.16f;
 if(fabsf(h)<.029f&&z>.823f&&z<1.17f)arrow=1;
 float radius=hypotf(z+1.026f,h);
 float service=fabsf(radius-.145f)<.019f;
 if(fabsf(h)<.019f&&fabsf(z+1.026f)<.205f)service=1;
 if(radius<.09f&&h>.039f)service=open;
 float line1=(.657f-z)/.0276f;
 int symbol=int(floorf(line1/6.27f));
 int code=(symbol*5+4+(symbol>3?gate+3:0))%12;
 float text=symbol>=0&&symbol<8?stencil(code,line1-6.27f*symbol,(h-.013f)/.0291f,px/.028f):0;
 float line2=(.656f-z)/.0186f;
 int digit=int(floorf(line2/6.28f));
 float floor=digit>=0&&digit<4?stencil(12+digit,line2-6.28f*digit,(h+.167f)/.0177f,px/.018f):0;
 float x=.104f-z;
 float strip=0;
 if(x>=0&&x<.756f&&fabsf(h+.113f)<.031f&&fract(x/.0945f)<.77f)
   strip=mix(.124f,.913f,ease(x-.03f,x+.06f,.793f*open));
 float glass=.68f+.236f*film+.197f*age;
 V white=v(2.16f,1.69f,.97f);
 V transit=mix(v(.168f,.771f,1.63f),v(.256f,1.63f,1.013f),open);
 V lamps=transit*(service*1.306f+strip*.87f)+white*(text*.986f+floor*.681f+arrow*1.88f);
 return lamps*(glass*lamp);
}
}
