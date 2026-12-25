#pragma once
namespace anchorage {
FN bool surface(U mat){return mat==STATION_SHELL||mat==STATION_ROOMS;}
D float sunrise(V pos){
 V centre=pos+v(0,R,0);
 float along=dot(centre,P.sun);
 float height=sqrtf(fmaxf(0.f,dot(centre,centre)-along*along))-R;
 return along>0?1.f:ease(0,430000,height);
}
D V finish(V x,V n,V d,Face f,float px,float shutter,V& base,float& gloss){
 V q=localPoint(x,P.station[0],P.station[1],shutter,stationScale);
 V l=packet::local(P.station[0],n);
 bool deck=fabsf(l.y)>.7f;
 float a=deck?q.x:q.x*l.z-q.z*l.x,b=deck?q.z:q.y;
 float foot=px/(stationScale*fmaxf(.2f,-dot(d,n)));
 float tone=1;
 for(int k=0;k<3;k++){
   float size=k==0?17.f:k==1?6.1f:2.3f;
   float keep=ease(.9f,.2f,foot/size);
   float u=a/size+31*f.seed,w=1.6f*b/size;
   float seam=packetSlot(u+.5f,.025f,foot/size)+packetSlot(w+.5f,.04f,1.6f*foot/size);
   tone*=1+keep*(.46f*(hash2(u,w+7*k)-.5f)-.38f*seam);
 }
 base=mix(v(.071f,.083f,.098f),v(.267f,.258f,.241f),f.seed)*tone;
 gloss=.16f;
 if(f.mat==STATION_SHELL)return rgb(0);
 float ward=hash2(a/29+9*f.seed,b/23),block=hash2(a/7.3f+5*f.seed,b/9.1f);
 float busy=mix(.45f,ease(.22f,.71f,.55f*block+.45f*ward),ease(.8f,.2f,foot/7.3f));
 float across=a/1.7f,up=b/2.6f;
 float lit=mix(.5f,ease(.38f,.62f,hash2(across,up)),ease(.9f,.25f,foot/1.7f));
 float pane=packetSlot(across,.31f,foot/1.7f)*packetSlot(up,.21f,foot/2.6f);
 V hue=mix(mix(v(1.f,.51f,.193f),v(1.f,.72f,.397f),ward),v(.49f,.77f,1.f),ease(.83f,.88f,block));
 return hue*((19.f-13.8f*sunrise(x))*busy*lit*pane);
}
}
