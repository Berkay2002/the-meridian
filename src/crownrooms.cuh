#pragma once
#include "crownframe.h"

struct CrownView{float s,slide,climb,dusk;};
D CrownView crownView(V p,V n,V d){
 V q=p-v(0,0,P.terminal);
 float into=fmaxf(.19f,fabsf(dot(d,n)));
 return {q.x*n.z-q.z*n.x,(d.x*n.z-d.z*n.x)/into,d.y/into,1-.8f*ease(.05f,.52f,P.sun.y)};
}
D float averaged(float detail,float mean,float size,float px){
 return mix(mean,detail,ease(.84f,.31f,px/size));
}
D float ruled(float x,float half,float pitch,float px){
 return averaged(line(x+.5f,half),half,.45f*pitch,px);
}
D float bars(float a,float b){return 1-(1-a)*(1-b);}
D V publicRooms(V p,V n,V d,Face f,float px,V& base,float& gloss){
 constexpr float gallery=13,depth=10;
 CrownView w=crownView(p,n,d);
 float y=p.y-f.seed*8192,row=fract(y/gallery),storey=floorf(y/gallery);
 float h=row+w.climb*depth/gallery,back=w.s+w.slide*depth;
 float ceiling=ease(.8f,1.03f,h),floor=ease(.19f,-.05f,h);
 float column=averaged(line(back/19,.17f),.17f,4.1f,px);
 float hue=hash2(back/38+17,storey),shop=hash2(back/19,storey+53);
 float lamps=averaged(line(w.s/9.5f,.23f)*line(row-.31f,.1f),.031f,2.3f,px);
 float crowd=averaged(float(hash2(w.s/1.4f,storey+91)>.56f)*ease(.17f,.14f,row),.07f,1.4f,px);
 float slab=averaged(ease(.15f,.11f,row)+ease(.93f,.965f,row),.18f,2.9f,px);
 float mullion=averaged(line(w.s/9.5f+.5f,.11f),.11f,1.9f,px);
 float wall=(.07f+.46f*h*h)*(1-.79f*column)*(.31f+1.13f*shop);
 float room=mix(mix(wall,.97f,ceiling),.17f,floor);
 float glass=(1-.89f*slab)*(1-.76f*mullion)*(1-.62f*crowd);
 V tint=mix(v(1.61f,.73f,.23f),hue<.76f?v(1.67f,.92f,.39f):v(1.11f,1.01f,.79f),ease(.31f,.74f,hue));
 base=mix(v(.09f,.075f,.058f),v(.021f,.027f,.031f),glass);
 gloss=.31f*glass+.08f;
 return tint*((room*glass+1.3f*lamps)*w.dusk*1.13f);
}
D float treeRow(CrownView w,float storey,float row,float setback,float spacing,float leaves,V& leaf){
 constexpr float tier=26;
 float back=w.s+w.slide*setback,cell=floorf(back/spacing),height=row*tier+w.climb*setback;
 float key=hash2(cell+setback*7,storey+3);
 float radius=spacing*(.36f+.27f*key),top=5+9.4f*hash2(cell+61,storey+setback);
 V q=v((fract(back/spacing)-.5f)*spacing,(height-top)*.87f,0);
 float crown=ease(radius+.7f,radius-1.1f,len(q)+2.7f*(leaves-.5f));
 float trunk=ease(.79f,.41f,fabsf(q.x))*ease(top,top-1,height);
 float shade=sat(.47f+.53f*q.y/radius);
 leaf=mix(v(.019f,.031f,.011f),mix(v(.163f,.187f,.043f),v(.231f,.137f,.046f),ease(.74f,.86f,key)),shade*(.41f+.59f*leaves));
 return fmaxf(crown,.83f*trunk);
}
D V gardenRooms(V p,V n,V d,Face f,float px,V& base,float& gloss){
 constexpr float tier=26;
 CrownView w=crownView(p,n,d);
 float y=p.y-f.seed*8192,row=fract(y/tier),storey=floorf(y/tier)+floorf(f.seed*7919);
 float leaves=noise(v(w.s*.53f,y*.47f,storey*1.7f)),vines=noise(v(w.s*.37f,y*.043f,storey*3.1f));
 float height=row+w.climb*17/tier;
 float lamp=ease(.31f,1.03f,height),pool=.37f+.63f*averaged(line((w.s+w.slide*17)/13,.53f),.53f,4,px);
 V light=mix(v(1.31f,.77f,.29f),v(1.03f,.91f,.57f),hash2(floorf((w.s+w.slide*17)/26),storey+9))*(.034f+.53f*lamp*lamp*pool);
 V distant,close;
 float behind=treeRow(w,storey,row,11,11.3f,leaves,distant),front=treeRow(w,storey,row,3,8.7f,leaves,close);
 float hanging=ease(-.05f,.07f,row-1.31f+.79f*vines);
 V scene=mix(light,distant*1.21f+light*.13f,behind);
 scene=mix(scene,close*.93f,fmaxf(front,.86f*hanging));
 scene=mix(v(.137f,.111f,.043f),scene,ease(.84f,.31f,px/4.7f));
 float frame=averaged(fmaxf(line(w.s/7+.5f,.085f),line(row*3+.5f,.06f)),.14f,1.1f,px);
 base=mix(v(.019f,.029f,.021f),v(.21f,.19f,.15f),frame);
 gloss=.29f-.13f*frame;
 return scene*((1-.79f*frame)*w.dusk*1.19f);
}
D V liftCore(V p,V n,V d,Face f,float px,V& base,float& gloss){
 constexpr float laneWidth=7.4f,spacing=268,car=10.5f;
 CrownView w=crownView(p,n,d);
 float lane=floorf(w.s/laneWidth),key=hash2(lane+37,floorf(f.seed*61));
 float speed=(hash2(lane,71)<.5f?-1.f:1.f)*(9+8*key);
 float ride=fract((p.y-speed*P.time)/spacing+key)*spacing;
 float cab=ease(-.5f*px,.5f*px,ride)*ease(car+.5f*px,car-.5f*px,ride);
 float across=fract(w.s/laneWidth);
 float inset=averaged(ease(.08f,.15f,across)*ease(.92f,.85f,across),.8f,1.2f,px);
 float guide=averaged(line(w.s/laneWidth+.5f,.09f),.09f,1.4f,px);
 float landing=averaged(line(p.y/26.5f,.047f),.047f,2.5f,px);
 float tie=averaged(line(p.y/13.25f+.5f,.07f),.07f,1.8f,px);
 base=mix(v(.023f,.031f,.038f),v(.24f,.19f,.13f),sat(guide+.6f*tie));
 gloss=.21f;
 return (v(2.38f,1.71f,.87f)*(cab*inset)+v(1.52f,.77f,.27f)*(landing*inset*.53f)+v(.071f,.046f,.026f))*w.dusk;
}
D V crownPlanting(V p,Face f,float px,V& base,float& gloss){
 float leaf=mix(.5f,noise(p*v(.61f,.53f,.61f)),ease(2.9f,.7f,px));
 V green=mix(v(.021f,.043f,.013f),v(.121f,.157f,.041f),.44f*leaf+.49f*f.seed);
 base=f.seed>.87f?mix(v(.13f,.041f,.028f),v(.39f,.17f,.11f),leaf):green;
 gloss=.03f;
 return base*(.31f*(1-ease(.05f,.52f,P.sun.y)));
}
D V crownDeck(V p,Face f,float px,V& base,float& gloss){
 V q=p-v(0,0,P.terminal);
 float slab=averaged(hash2(q.x/7.1f,q.z/7.1f),.5f,3,px);
 float scorch=ease(.47f,.73f,noise(q*.041f+v(0,f.seed*31,0)));
 float wet=noise(q*.016f+v(7,3,f.seed*17));
 float joint=averaged(fmaxf(line(q.x/7.1f+.5f,.05f),line(q.z/7.1f+.5f,.05f)),.09f,1,px);
 base=mix(v(.084f,.096f,.107f),v(.231f,.229f,.216f),.55f*slab+.45f*wet)*((1-.57f*scorch)*(1-.38f*joint));
 gloss=.11f+.27f*ease(.51f,.76f,wet);
 return rgb(0);
}
D V crownCrew(Face f,V& base,float& gloss){
 float s=f.seed;
 base=s<.17f?v(.38f,.096f,.041f):s<.34f?v(.46f,.31f,.105f):s<.52f?v(.061f,.151f,.169f):
      s<.71f?v(.33f,.32f,.29f):s<.86f?v(.082f,.095f,.121f):v(.58f,.55f,.47f);
 gloss=.09f;
 return rgb(0);
}
D V pierGlass(V p,V n,V d,Face f,float px,V& base,float& gloss){
 using namespace crown;
 int id=int(f.seed);
 V q=p-v(0,0,P.terminal)-section(id,p.y);
 float bay=(atan2f(q.z/.91f,q.x)/(2*PI)+.5f)*flutes;
 float cell=2*PI*hypotf(q.x,q.z/.91f)/(flutes*8),wide=px/fmaxf(.19f,fabsf(dot(n,d)));
 float along=(p.y-crown::base)*courses/(peak(id)-crown::base);
 float floor=along*storeys,pane=bay*8,scale=radius(id,p.y)/133,size=px/fmaxf(.3f,scale);
 float fine=ease(3.1f,.7f,size),coarse=ease(7.7f,1.9f,size);
 float row=fract(floor+.28f*d.y),panel=fract(pane+.31f*(d.x*n.z-d.z*n.x));
 float rise=(peak(id)-crown::base)/(courses*storeys);
 float frame=bars(ruled(floor,.13f,rise,px),ruled(pane,.075f,cell,wide));
 float suite=hash2(bay*.5f+id*57,floorf(floor*.25f)+31*id);
 float dusk=1-.8f*ease(.05f,.52f,P.sun.y);
 float glow;V tint;
 if(use(id,int(floorf(along)))==Home){
   float level=along*4,high=fract(level+.11f*d.y);
   float unit=hash2(bay*2+id*179,level),desk=averaged(hash2(pane+id*964,level),.5f,.62f*cell,wide),stack=hash2(bay*2+id*7,floorf(level*.25f));
   float lived=ease(.43f,.53f,.67f*unit+.33f*stack);
   float opening=ease(.17f,.27f,high)*ease(.99f,.84f,high)*(.45f+.55f*averaged(ease(.07f,.21f,panel)*ease(.94f,.85f,panel),.75f,.62f*cell,wide));
   glow=.017f+mix(.21f,lived*(.31f+.49f*unit+.31f*desk)*mix(.63f,opening*(.62f+.61f*high),fine),coarse);
   tint=mix(v(1.57f,.749f,.267f),v(1.31f,.86f,.49f),stack);
 }else{
   float plate=hash2(bay*.2f+id*13,floor),desk=averaged(hash2(pane+id*41,floor),.5f,.62f*cell,wide);
   float work=ease(.37f,.66f,.57f*suite+.43f*plate);
   float lamps=mix(.74f,.38f+.94f*ease(.51f,.88f,row),fine);
   glow=.031f+mix(.12f,.29f*work*(.72f+.45f*desk),coarse)*lamps;
   tint=mix(v(.91f,.83f,.67f),v(.43f,.66f,.87f),ease(.28f,.73f,hash2(bay*.4f+id*5,along*.5f)));
 }
 V glass=mix(v(.011f,.024f,.033f),v(.037f,.077f,.089f),suite);
 base=mix(glass,v(.108f,.091f,.072f),frame);
 gloss=.51f-.31f*frame;
 return tint*(glow*dusk*(1-.86f*frame));
}
