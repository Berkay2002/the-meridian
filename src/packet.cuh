#pragma once
#include "packet_layout.h"

D float packetSlot(float phase,float halfWidth,float footprint){
 float width=fmaxf(.001f,fminf(1,footprint));
 float d=fabsf(fract(phase)-.5f);
 float lo=d-.5f*width,hi=d+.5f*width;
 float a=fmaxf(0.f,fminf(hi,halfWidth)-fmaxf(lo,-halfWidth));
 return (a+fmaxf(0.f,hi+halfWidth-1.f))/width;
}
D V packetLamp(U m){
 switch(m){
   case LINER_RED:return v(4.5f,.213f,.041f);
   case LINER_GUIDE:return v(.503f,1.074f,1.316f);
   case LINER_WORK:return v(2.94f,1.652f,.737f);
   case LINER_PLASMA:return v(.213f,.614f,.826f);
   case LINER_HOT:return v(2.48f,3.99f,5.97f);
   default:return rgb(0);
 }
}
D V packetFinish(V x,V n,V d,Face f,float px,float shutter,V& base,float& gloss){
 Cam ship=outbound(P.liner,P.time+shutter/48.f);
 V q=packet::local(ship,(x-ship.o)/linerScale);
 V local=packet::local(ship,n);
 float front=fabsf(local.x),side=fabsf(local.z),up=fabsf(local.y);
 float a=front>fmaxf(side,up)?q.z:q.x;
 float b=up>fmaxf(side,front)?q.z:q.y;
 float footprint=px/(linerScale*fmaxf(.19f,-dot(d,n)));
 float pull=ease(1.81f,.23f,footprint);
 V pigment;
 switch(f.mat){
   case LINER_IVORY:pigment=v(.563f,.548f,.489f);gloss=.234f;break;
   case LINER_PLATE:pigment=v(.313f,.335f,.342f);gloss=.282f;break;
   case LINER_GUNMETAL:pigment=v(.131f,.149f,.167f);gloss=.413f;break;
   case LINER_GRAPHITE:pigment=v(.043f,.05f,.057f);gloss=.112f;break;
   case LINER_BRONZE:pigment=v(.367f,.198f,.081f);gloss=.51f;break;
   case LINER_OXIDE:pigment=v(.461f,.097f,.039f);gloss=.198f;break;
   case LINER_RADIATOR:{
      float fins=packetSlot(.493f*a+.187f*b,.141f,footprint*.61f);
      float div=packetSlot(.113f*b,.028f,footprint*.113f);
      base=v(.052f,.055f,.061f)*(.52f+1.91f*fins+1.92f*div);gloss=.133f+.21f*fins;
      return rgb(0);
   }
   case LINER_GLASS:
   case LINER_CABINS:{
      bool dark=f.mat==LINER_GLASS;
      float u=a*2.58f,w=b*3.89f;
      float row=hash2(.21f*u,w);
      float transom=packetSlot(w,.113f,footprint*3.89f);
      float lit=.045f+.9f*ease(.228f,.812f,row);
      float group=ease(.18f,.61f,hash2(.018f*u,.119f*w));
      float pick=mix(.702f,ease(.17f,.49f,hash2(u,w)),ease(.36f,.073f,footprint));
      float casement=transom*packetSlot(u,.311f,footprint*2.58f);
      lit=mix(.423f,lit,ease(.63f,.12f,footprint));
      float bright=lit*pick*(.25f+.75f*group);
      base=mix(v(.018f,.033f,.042f),v(.12f,.131f,.154f),sat(1-casement)*.45f);
      gloss=dark?.69f:.29f;
      V hue=row>.941f?v(.455f,.702f,.895f):v(1,.569f,.241f);
      return hue*(dark?.23f:2.15f)*bright*(.022f+.978f*casement);
   }
   default:{
     base=v(.073f,.082f,.089f);gloss=.31f;
     V lamp=packetLamp(f.mat);
     if(f.mat==LINER_HOT||f.mat==LINER_PLASMA){
       float vein=noise(q*.718f+v(.51f*P.time,0,0));
       float chimney=noise(q*v(.46f,.16f,.16f));
       lamp=lamp*(.213f+1.47f*vein*vein+.46f*chimney);
     }
     return lamp*(.66f+.34f*sat(-dot(n,d)));
   }
 }
 float wind=noise(q*v(.023f,.18f,.084f));
 float smoke=noise(q*v(.055f,.93f,.59f));
 float heat=noise(q*.0217f+v(-1,11,7));
 float patina=.43f*wind+.27f*heat+.3f*smoke;
 float strip=hash2(a*.028f,b*.109f);
 float panels=1;
 for(int pass=0;pass<3;++pass){
    float k=pass==0?.053f:pass==1?.211f:.84f;
    float w=b*k*(pass==1?1.31f:2.13f),u=a*k+hash2(w,49+pass);
    float weight=ease(1.1f,.14f,footprint*k);
    float seam=packetSlot(u+.5f,.014f,footprint*k)+packetSlot(w+.5f,.021f,footprint*k*1.91f);
    float bevel=packetSlot(w+.461f,.012f,footprint*k*1.91f);
    float tile=hash2(u,w);
    float vent=ease(.823f,.91f,tile)*packetSlot(u,.369f,footprint*k)*packetSlot(w,.298f,footprint*k*2);
    float slat=packetSlot(7*u,.248f,footprint*k*7);
    panels*=1+weight*((tile-.5f)*(pass==0?.435f:pass==1?.244f:.11f)
              -.56f*seam+.22f*bevel-(.26f+.51f*slat)*vent);
 }
 float scale=.82f+.39f*patina;
 float bleed=ease(.52f,.813f,wind*.62f+smoke*.4f)*pull;
 float stains=(f.mat==LINER_IVORY||f.mat==LINER_PLATE)?.31f:.14f;
 base=mix(pigment,pigment*v(.744f,.421f,.218f),bleed*stains);
 base=base*(scale*fmaxf(.081f,panels)*(.92f+.147f*f.seed)*(.91f+.19f*strip));
 gloss*=.88f+.22f*patina-.48f*bleed;
 float row=b*1.48f+strip;
 float rank=hash2(a*.145f,row);
 float occupied=ease(.689f,.91f,rank)*ease(.31f,.85f,strip);
 float width=packetSlot(a*1.112f,.233f,footprint*1.112f);
 float pane=width*packetSlot(row,.128f,footprint*1.48f);
 return v(.829f,.501f,.198f)*(occupied*pane*(.061f+.939f*side)*ease(118,64,q.x));
}

D V packetBounce(V pos,V n,V d,V origin,V down,float shutter,float gloss,V& light){
 Cam ship=outbound(P.liner,P.time+shutter/48.f);
 V q=packet::local(ship,(pos-ship.o)/linerScale);
 V local=packet::local(ship,n);
 float facing=sat(dot(n,down));
 float sky=sat(.5f+.5f*dot(n,down));
 V ambient=v(.014f,.017f,.021f)+v(.154f,.171f,.196f)*(sky*sky);
 float limb=powf(sat(dot(unit(-d+down),n)),16.f);
 light=light+v(.054f,.069f,.079f)*(limb*gloss*facing);
 float rim=powf(1-sat(-dot(n,d)),3.f);
 ambient=ambient+v(.143f,.163f,.186f)*(rim*sat(.5f+dot(n,P.sun)));
 if(q.y<0&&q.x>-137&&q.x<126){
    float onDeck=ease(0,-26,q.y);
    int j=int(fminf(packet::piers-1,fmaxf(0,roundf((q.x-packet::pier(0)-3.6f)/29.f))));
    V colour=packet::dockTint(j);
    for(int s=-1;s<2;s+=2){
       V path=packet::flood(j,float(s))-q;
       float r2=dot(path,path);
       V beam=unit(packet::world(ship,path));
       float inc=sat(dot(n,beam))*(.21f+.79f*sat(.35f+dot(beam,ship.u)));
       if(inc>0&&r2<1960.f){
          Face other;float t;
          if(!trace(origin,beam,other,t,shutter)||t*t>r2*linerScale*linerScale*.938f){
             ambient=ambient+colour*(onDeck*inc*148/(r2+10));
          }
       }
       ambient=ambient+colour*(onDeck*3.13f/(r2+23));
    }
 }
 if(q.x<-109){
    V rot=q-packet::terminal();
    float beam=len(v(rot.x,0,rot.z));
    float pool=ease(6,0,fabsf(beam-21.38f))*ease(12,1,fabsf(rot.y+13.61f));
    float deck=ease(13,0,fabsf(beam-36.5f))*ease(12,1,fabsf(rot.y+7.13f));
    ambient=ambient+v(.429f,.203f,.057f)*(pool+.53f*deck);
 }
 if(q.x>132){
    for(int i=0;i<packet::drives;i++){
       auto drive=packet::drive(i);
       V delta=(q-drive.lip)/drive.size+v(.38f,0,0);
       float r2=dot(delta,delta);
       float flux=(.143f+.857f*sat(-dot(unit(delta),local)))*ease(-2.41f,-.41f,delta.x);
       ambient=ambient+v(.071f,.219f,.337f)*(flux/(.39f+r2));
    }
 }
 return ambient;
}
D V exhaust(V o,V d,float t,float shutter){
 Cam ship=outbound(P.liner,P.time+shutter/48.f);
 V p=packet::local(ship,(o-ship.o)/linerScale);
 V ray=packet::local(ship,d);
 V q=p-v(216,.5f,0);
 float along=fminf(t/linerScale,fmaxf(0,-dot(q,ray)));
 if(dot(q+ray*along,q+ray*along)>22500)return rgb(0);
 float depth=t/linerScale,em=0;
 for(int j=0;j<packet::drives;j++){
    auto drive=packet::drive(j);
    for(int k=0;k<3;k++){
       float width=1<<k;
       float radius=drive.size;
       float sigma=radius*(.173f+.184f*width);
       V scale=v(1.f/(radius*.751f*width),1.f/sigma,1.f/sigma);
       V dir=ray*scale,origin=(p-drive.lip-v(radius*(.651f*width-.84f),0,0))*scale;
       float inv=rsqrtf(dot(dir,dir)),a=-dot(origin,dir)*inv;
       V near=origin+dir*(a*inv);
       float r2=dot(near,near);
       if(r2>8)continue;
       float segment=.5f*(erff(a)+erff(depth/inv-a));
       em+=fmaxf(0,segment)*expf(-r2)*inv/(width*width*radius);
    }
 }
 return v(.123f,.237f,.294f)*em;
}
