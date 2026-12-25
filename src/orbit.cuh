#pragma once
#define D static __forceinline__ __device__
D float fract(float a){return a-floorf(a);}
D float noise(V q){return tex3D<float>(P.noise,q.x/weatherfield::lattice,q.y/weatherfield::lattice,q.z/weatherfield::lattice);}
D float fbm(V p){
 float a=.51f,s=0;
 for(int i=0;i<6;i++){s+=a*noise(p);a*=.5f;p=v(p.z,p.x,p.y)*2.09f+v(7,19,3);}
 return s;
}
D float line(float x,float w){return ease(w,0.f,fabsf(fract(x)-.5f));}
D float peak(float t,float rate){return expf(-fmaxf(0,t)*rate);}
D V space(V d,float glint){
 V stars=rgb(0);
 float sx=atan2f(d.x,d.z)*265,sy=asinf(fmaxf(-1,fminf(1,d.y)))*265;
 float id=hash2(sx,sy);
 float dx=fract(sx)-.22f-.56f*fract(id*113);
 float dy=fract(sy)-.22f-.56f*fract(id*537);
 float power=fract(id*3373);
 float profile=expf(-(dx*dx+dy*dy)*(360-203*power));
 stars=mix(v(.48f,.65f,1.f),v(1,.83f,.64f),fract(id*913))*
    (profile*(.033f+power*power*power*.694f)*ease(.935f,.975f,id));
 float dust=fbm(d*4.2f+v(7,31,9));
 float arm=expf(-4.3f*fabsf(d.y-.31f*d.x+.06f+.52f*(dust-.5f)));
 V cirrus=mix(v(.006f,.012f,.026f),v(.036f,.013f,.006f),ease(.42f,.63f,dust));
 return stars+cirrus*(arm*ease(.24f,.68f,dust)*.36f)+v(.00072f,.00129f,.00281f)+v(1,.75f,.49f)*(peak(glint,350)+peak(glint,42000)*28);
}
struct Settlement {float avenue,build,density,lamps,glass,sector,deck,windows,u,w,gap,seed;};
D Settlement quarters(float x,float z,float footprint,float phase){
 float scale=158000.f;
 float a=x/scale,b=z/scale;
 float d0=20,d1=20,u=0,w=0,seed=0;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
   float sx=floorf(a)+i,sz=floorf(b)+j;
   float value=hash2(sx+19,sz-71);
   float du=a-sx-.16f-.68f*value;
   float dw=b-sz-.16f-.68f*hash2(sx,sz);
   float d=du*du+dw*dw;
   if(d<d0){d1=d0;d0=d;u=du;w=dw;seed=hash2(sx-39,sz+41);}
   else d1=fminf(d1,d);
 }
 float gap=sqrtf(d1)-sqrtf(d0);
 float px=footprint/scale;
 float edge=ease(.009f+px*1.36f,0,gap)*(.009f/(.009f+.95f*px));
 float hub=expf(-d0*(45+seed*142))*ease(.23f,.84f,seed);
 float theta=PI*(.03f+.88f*seed),cs=cosf(theta),sn=sinf(theta);
 float gx=u*cs-w*sn,gz=w*cs+u*sn;
 float deck=0,windows=0;
 for(int i=0;i<3;i++){
   float nx=(i==0?7.f:i==1?29.f:139.f)*(.71f+.89f*fract(seed*35));
   float tx=gx*nx,tz=gz*nx*(.52f+1.23f*seed);
   tx+=.77f*hash2(tz,seed*78);
   float slab=hash2(tx+floorf(seed*79),tz-134);
   float lx=fract(tx),lz=fract(tz);
   float edgeX=fminf(lx,1-lx),edgeZ=fminf(lz,1-lz);
   float h=fract(slab*317),lit=fract(slab*51);
   float inset=.017f+.076f*h*h;
   float roof=ease(inset,inset+.018f,fminf(edgeX,edgeZ));
   float shadow=ease(.03f,.05f,lx)*ease(.025f,.055f,lz);
   float stepX=ease(.075f,.125f,lx)*ease(.23f,.16f,lx);
   float stepZ=ease(.073f,.11f,lz)*ease(.19f,.13f,lz);
   float wing=ease(.51f,.6f,lx)*ease(.62f,.72f,lz)*ease(.18f,.43f,h);
   float tones=.214f+.69f*slab+.24f*stepX+.15f*stepZ-.39f*wing;
   float service=hash2(floorf(tx*5),floorf(tz*8));
   float rack=ease(.68f,.78f,service)*ease(.11f,.17f,edgeX)*ease(.12f,.18f,edgeZ);
   float ducts=(fract(lx*23)<.36f?.28f:.84f);
   float bay=mix(tones,ducts,rack)*roof*shadow;
   float fade=ease(.68f,.084f,px*nx);
   deck+=(bay-.37f)*fade*(i==0?.51f:i==1?.348f:.25f);
   float lamps=line(lz-inset+.5f,.024f+px*nx*.28f);
   float strip=ease(.33f,.71f,hash2(tx*19,tz))*ease(.14f,.22f,edgeX);
   windows+=fade*lamps*strip*ease(.36f,.61f,lit)*(.024f/(.024f+px*nx*.28f));
 }
 gx+=.013f*sinf(gz*11+seed*18)+.006f*sinf(gz*29);
 gz+=.012f*sinf(gx*12+seed*23);
 float express=ease(.007f+px,.0f,fminf(fabsf(gx),fabsf(gz)))*(.007f/(.007f+px));
 float core=0,lights=0,panels=0,polish=0;
 for(int i=0;i<4;i++){
   float freq=i==0?9.f:i==1?29.f:i==2?93.f:337.f;
   float tx=gx*freq+.2f,tz=gz*freq*(.46f+.48f*seed);
   float h=hash2(tx+floorf(seed*135),tz-134);
   float fade=ease(.95f,.06f,px*freq);
   float lineWidth=.034f+fminf(.33f,px*freq);
   float alleys=fmaxf(line(tx+.5f,lineWidth),line(tz+.5f,lineWidth));
   float seam=alleys*(.034f/lineWidth);
   float weight=fade*(i==0?.51f:.97f-.067f*i);
   panels+=weight*((h-.5f)*.14f-seam*.54f);
   core+=weight*seam;
   float on=ease(.42f,.75f,h+.17f*phase);
   lights+=weight*(on*(.13f+seam*.91f)+.036f);
   if(i>0)polish+=weight*ease(.842f,.99f,h);
   if(i<3){
     float longWay=h>.66f?tx:tz,across=h>.66f?tz:tx;
     float parcel=hash2(longWay*4,across*15);
     float row=line(across*15,.19f);
     float coverage=ease(.105f,.006f,px*freq);
     panels+=coverage*(parcel-.5f)*.21f;
     polish+=coverage*ease(.65f,.92f,parcel)*row;
     lights+=coverage*row*ease(.48f,.97f,parcel)*on*.53f;
   }
 }
 float busy=ease(.21f,.85f,.54f*phase+.61f*seed+.3f*hub);
 return {edge+.48f*express+core*.51f,panels,busy,lights,polish,hub,deck,windows,gx,gz,gap,seed};
}
D V lunar(V p,V& n,V ray,float seed,float px,float shutter,U random){
 int id=int(seed);
 float geology=(seed-id)/.75f;
 V radius=p-P.moon[id];
 V radial=unit(radius);
 float scale=ease(.038f,.003f,px/len(radius));
 float talus=fbm(radial*42+rgb(9.f*id));
 float grit=noise(radial*303.f+v(7,19,51))-.5f;
 float cold=fbm(radial*5.7f+v(-19,71,26));
 V rough=v(noise(radial*109.f),noise(radial*139.f+rgb(4)),noise(radial*121.f+rgb(97)))-rgb(.5f);
 float value=sat(geology+((talus-.5f)*.71f+.19f*grit)*scale);
 V old=id?v(.118f,.097f,.086f):v(.076f,.097f,.134f);
 V high=id?mix(v(.558f,.382f,.231f),v(.588f,.587f,.536f),ease(.25f,.61f,cold)):v(.459f,.53f,.578f);
 V albedo=mix(old,high,value)*(.72f+.49f*talus);
 V grain=rough*((id?.144f:.15f)*scale);
 V normal=unit(mix(radial,n,id?.69f:.91f)+grain-radial*dot(grain,radial));
 float toSun=dot(normal,P.sun);
 float visible=0;
 if(toSun>0&&dot(radial,P.sun)>-.38f){
   V axis=unit(cross(P.sun,v(0,1,0)));
   float theta=2*PI*rnd(random+196),extent=.0043f*sqrtf(rnd(random+571));
   V L=unit(P.sun+(axis*cosf(theta)+cross(axis,P.sun)*sinf(theta))*extent);
   Face blocker{};float t;
   visible=!trace(p+radial*(id?72.f:25.f),L,blocker,t,shutter);
 }
 float view=sat(-dot(ray,normal)),flux=sat(toSun);
 float diffuse=.57f*flux+.43f*flux/(.16f+flux+view);
 float rim=powf(sat(1-view),4.f)*ease(.02f,.37f,flux);
 V direct=v(1.19f,1.083f,.955f)*albedo*((1.17f*diffuse+.083f*rim)*visible);
 float bounce=sat(dot(normal,unit(v(0,-R,0)-p)));
 V fill=v(.011f,.021f,.034f)*albedo*(.068f+.84f*bounce);
 n=normal;
 return direct+fill;
}
D V routeMap(V point){
 V uv=point*.0000024f;
 float x=point.x+.31f*point.y,z=point.z-.68f*point.y;
 x+=33600*(noise(uv*3)-.5f)+5900*(noise(uv*19)-.5f);
 z+=39000*(noise(uv*2.8f+rgb(37))-.5f)+7300*(noise(uv*16+rgb(11))-.5f);
 return v(x,0,z);
}
D V junction(float x,float z){
 return v(x+.12f+.76f*hash2(x+29,z),z+.12f+.76f*hash2(x,z-73),hash2(x+8,z+422));
}
D V interchange(float x,float z,float pitch,float footprint,float density){
 float a=x/pitch,b=z/pitch,px=footprint/pitch;
 V result=rgb(0);
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
   float u=floorf(a)+i,w=floorf(b)+j;
   V q=junction(u,w);
   float dx=a-q.x,dz=b-q.y;
   float r=sqrtf(dx*dx+dz*dz);
   float core=expf(-r*(25-15*q.z));
   result.y+=core*(.19f+.81f*q.z);
   for(int k=0;k<3;k++){
     if(k==2&&q.z<.51f)continue;
     V to=junction(u+(k!=1),w+(k!=0));
     float ux=to.x-q.x,uz=to.y-q.y;
     float along=sat((dx*ux+dz*uz)/(ux*ux+uz*uz));
     float ex=dx-along*ux,ez=dz-along*uz;
     float d=sqrtf(ex*ex+ez*ez);
     float width=.00073f+.00175f*to.z;
     float trunk=width/(width+px)*ease(width+px,0,d);
     float spur=width/(width+px*2)*ease(width*.52f+px,0,fabsf(d-.009f));
     float strip=.22f+.78f*hash2(along*53,q.z*145);
     float power=.035f+.965f*ease(.34f,.78f,to.z*.47f+q.z*.29f+density*.51f);
     result.x+=power*(trunk*(.42f+.71f*strip)+spur*strip*.65f);
     result.z+=power*expf(-d*59)*(.1f+.9f*strip);
   }
 }
 return result*ease(.09f,.012f,px);
}
D V switchyard(float x,float z,float footprint){
 float scale=743000;
 float a=x/scale,b=z/scale,px=footprint/scale;
 V yard=rgb(0);
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
   float s=floorf(a)+i,t=floorf(b)+j;
   float seed=hash2(s+854,t-19);
   auto node=[](float u,float w){
     return v(u+.18f+.64f*hash2(u,w+17),w+.18f+.64f*hash2(u-611,w),0);
   };
   V anchor=node(s,t),q=v(a,b,0)-anchor;
   float dist=len(q);
   if(dist<.265f&&seed>.672f){
     float r=.092f+.122f*fract(seed*11);
     float angle=atan2f(q.y,q.x)/PI;
     float tier=hash2(angle*23,seed*42);
     float d=dist-r;
     float w=.0052f;
     float mask=ease(w+px,0,fabsf(d))*(w/(w+px))*(.34f+.66f*tier);
     float rail=ease(.0021f+px,0,fabsf(d-.004f))*.0021f/(.0021f+px);
     float core=ease(.039f,.013f,dist);
     float fan=line(angle*11,.073f)*ease(.082f,.11f,dist)*ease(r+.01f,r,dist);
     float sector=ease(.27f,.58f,tier)*ease(.262f,.23f,dist);
     float active=ease(.31f,.65f,hash2(angle*6,seed*87));
     float throat=core*(1.3f*peak(dist,130)+.5f*line(angle*8,.21f)*ease(.004f,.011f,dist));
     yard=yard+v(mask+.62f*fan*sector+.61f*core,rail*sector,
        .61f*active*mask*ease(.24f,.62f,hash2(angle*195,seed*12))+.47f*throat);
   }
   if(seed<.19f)continue;
   for(int k=0;k<2;k++){
     V span=node(s+(k==0),t+(k==1))-anchor;
     float l=len(span),along=dot(span,q)/(l*l);
     if(along<0||along>1)continue;
     float offset=(span.x*q.y-span.y*q.x)/l-.109f*sinf(PI*along)*(seed-.45f);
     float width=.0034f+.0053f*fract(51*seed);
     float line0=ease(width+px,0,fabsf(offset))*width/(width+px);
     float edge=fabsf(fabsf(offset)-width*.72f);
     float line1=ease(.00118f+px,0,edge)*.00118f/(.00118f+px);
     float switches=hash2(along*113,71*seed);
     float junction=ease(.74f,.91f,hash2(along*21,seed*25)),berth=fract(along*21);
     float bank=sat(.5f+(.0145f*powf(4*berth*(1-berth),.7f)-fabsf(offset))/(px+.0004f))*junction;
     constexpr float gauge=.0044f;
     float tracks=mix(.36f,line(offset/gauge,.4f),ease(.0024f,.0009f,px));
     float cargo=tracks*(.5f+.5f*hash2(along*89,offset/gauge));
     yard=yard+v(line0+bank*.32f,line1*(.28f+.94f*switches)+bank*cargo*.68f,
                 line0*switches*.39f+bank*cargo*.36f);
   }
 }
 return yard*ease(.036f,.004f,px);
}
#include "cloud.h"
#include "airlight.h"
#include "night.cuh"
#include "dayworks.cuh"
D V planet(V point,V dir,float footprint){
 V n=unit(point+v(0,R,0));
 float c=dot(n,P.sun),day=ease(-.023f,.037f,c),night=1-ease(-.056f,.006f,c);
 V uv=point*.0000024f;
 float region=fbm(uv),dust=fbm(uv*7.9f);
 float tile=0,roads=0,lamp=0;
 float x=point.x+.41f*point.y,z=point.z-.73f*point.y;
 x+=117000*(noise(uv*.72f)-.5f)+19800*(noise(uv*5.f)-.5f);
 z+=118000*(noise(uv*.89f+v(47,2,4))-.5f)+15400*(noise(uv*4.f)-.5f);
 Settlement city=quarters(x,z,footprint,dust);
 for(int i=0;i<6;i++){
   float freq=.0000028f*powf(3.84f,float(i)),pixel=footprint*freq;
   float u=x*freq,w=z*freq,seed=hash2(u,w);
   float b=fract(u)-.5f,a=fract(w)-.5f;
   a+=.39f*(fract(seed*29)-.5f);b+=.39f*(fract(seed*19)-.5f);
   float r=sqrtf(a*a+b*b);
   float ring=line(r*(5+fract(seed*41)*6),.054f+fminf(.28f,pixel*4))*ease(.48f,.39f,r);
   float spoke=line(atan2f(b,a)*1.90986f,.046f+fminf(.3f,pixel*2));
   float grid=fmaxf(line(u+.5f,.014f+pixel),line(w+.5f,.014f+pixel));
   float fade=ease(.165f,.006f,pixel);
   float intact=ease(.37f,.63f,noise(point*(freq*12.7f)+rgb(7)));
   float lanes=fmaxf(grid*.13f,(seed>.7f?fmaxf(ring,spoke*.44f)*intact*ease(.368f,.252f,r):0.f));
   roads+=fade*lanes*(.4f+seed)*(.45f/(.45f+pixel*32));
   lamp+=fade*(lanes*.8f+.1f)*ease(.8f,1.f,noise(point*(freq*72)))*2;
   tile+=fade*(seed-.5f)*.108f;
   float k=x;x=.8f*x+.6f*z;z=-.6f*k+.8f*z;
 }
 float works=0,alloy=0,groove=0;
 x=point.x+.31f*point.y;z=point.z-.63f*point.y;
 for(int level=0;level<4;level++){
    float pitch=810000.f*powf(.278f,float(level));
    float a=x/pitch+.53f,b=z/pitch+.51f;
    float cell=hash2(a,b);
    float h=fract(a)-.5f+.23f*(fract(cell*77)-.5f);
    float k=fract(b)-.5f+.23f*(fract(cell*231)-.5f);
    float radius=sqrtf(h*h+k*k),angle=atan2f(k,h)/PI;
    float mx=fract(27*cell);
    float fade=ease(.048f,.006f,footprint/pitch);
    float trim=ease(.33f,.284f,radius)*fade;
    float interruptions=hash2(angle*17,13+floorf(radius*14)+floorf(cell*156));
    trim*=ease(.13f,.61f,interruptions)*(.21f+.79f*ease(.36f,.81f,cell));
    trim*=.31f+.69f*ease(.24f,.56f,noise(v(a,b,13)*6));
    float r=radius*(8+5*mx);
    float channel=line(r+.5f,.119f);
    float rail=line(r+.61f,.043f);
    float spoke=line(angle*(3+floorf(mx*9)),.08f);
    float sector=hash2(floorf(angle*29),floorf(4*r));
    float hubs=trim*(.22f+cell*.59f)*(.34f+.66f*ease(.37f,.72f,hash2(h*23,k*23)));
    works+=hubs*(channel*.79f+spoke*.44f+.3f*sector);
    alloy+=hubs*(rail*(.68f+.32f*sector)+spoke*.34f+sector*.13f);
    groove+=hubs*line(r+.39f,.17f);
    float strand=line(b+.51f,.026f)*line(b*42,.31f);
    float joints=.15f+.85f*ease(.22f,.69f,hash2(a*9,b+.9f));
    alloy+=strand*.32f*fade*joints;
    works+=line(b+.5f,.023f)*.23f*fade*joints;
    float tmp=x;x=.578f*x+.816f*z;z=-.816f*tmp+.578f*z;
 }
 float borough=ease(.29f,.68f,region*.6f+dust*.4f+tile*.54f);
 float phase=hash2(uv.x*9,uv.z*9);
 night=mix(night,ease(-.02f,.045f,-c+.11f*(phase-.5f)),.25f);
 float arteries=line(1.38f*region+1.57f*dust,.077f)*ease(.41f,.59f,region);
 float lights=(.022f+borough*1.07f)*(.018f+roads*.45f+lamp*2.7f+powf(dust,6)*1.48f+arteries*.12f)+alloy*.49f;
 lights*=.69f+.31f*ease(-.09f,.04f,-c+phase*.21f-.11f);
 float nodes=city.density*(.26f+1.23f*borough);
 float fine=noise(uv*83)*.6f+noise(uv*193+v(7,4,0))*.4f;
 float network=(.31f*city.avenue+.42f*city.lamps+.089f*city.sector)*(.18f+2.f*fine*fine);
 float switchOn=ease(-.075f,.024f,-c+.061f*(phase-.5f));
 lights=lights*.66f+network*(.18f+nodes)*(.31f+.69f*switchOn);
 V base=mix(v(.075f,.096f,.12f),v(.39f,.32f,.25f),sat(.4f+tile+dust-.5f));
 base=base*fmaxf(.14f,.57f+.31f*city.density+1.23f*city.build-.48f*city.avenue+.34f*fine);
 base=mix(base,v(.14f,.22f,.28f),sat(.20f*city.glass));
 base=base*(1-.79f*sat(works)-.17f*sat(groove))+v(.63f,.51f,.37f)*(alloy*.82f);
 V sunColor=mix(v(1.7f,.42f,.085f),v(1.64f,1.55f,1.39f),ease(0,.35f,c));
 float spark=peak(1-dot(n,unit(P.sun-dir)),152);
 float streets=city.avenue*ease(.28f,.61f,fine)+city.lamps*.54f;
 lights*=mix(1.f,.26f+1.04f*sat(streets+.32f*city.glass),night);
 V result=base*(.36f+.64f*borough)*(1-.94f*sat(roads))*(rgb(.021f)+sunColor*(.18f*day+sat(c)))+
   sunColor*(spark*dust*day*.32f)+mix(v(1,.42f,.115f),v(.34f,.65f,.92f),ease(.5f,.69f,region))*lights*(.12f+night*1.27f);
 float spine=city.avenue*(.37f+1.38f*city.glass)*(.32f+1.13f*fine);
 result=result+v(1,.79f,.46f)*(day*sat(c)*(.68f*spine+.25f*city.lamps+.11f*city.sector));
 result=result+v(.6f,.87f,1.f)*(day*sat(c)*.31f*city.glass*city.density);
 result=result+v(.72f,.89f,1.f)*(city.glass*day*(.044f+.31f*spark)*fine)+
   (v(.14f,.28f,.47f)*city.sector+v(.93f,.72f,.47f)*city.avenue)*((.028f+nodes*.21f)*switchOn*fine);
 const V route=routeMap(point);
 float sx=route.x,sz=route.z;
 V links=interchange(sx,sz,312000,footprint,dust)+
         interchange(.83f*sx-.56f*sz,.56f*sx+.83f*sz,90300,footprint,region)*.76f;
 float windows=ease(.33f,.78f,noise(uv*81)*.45f+noise(uv*197)*.55f);
 float fringe=ease(-.04f,.47f,c);
 float dusk=1-ease(.025f,.24f,c);
 float sparkle=.17f+2.35f*windows*windows;
 V copper=v(1,.425f,.103f),pale=v(.74f,.862f,1);
 V colour=mix(copper,pale,ease(.51f,.69f,region+.115f*(dust-.5f)));
 float litArea=(.6f+1.23f*dusk)*(.3f+.7f*ease(.16f,.49f,dust));
 float buildUp=ease(0,.41f,links.y+.4f*links.z);
 float pin=.17f+.83f*ease(.34f,.78f,fine);
 float steel=ease(.15f,.79f,fine+.37f*city.build);
 V plating=mix(v(.048f,.061f,.082f),v(.44f,.415f,.38f),steel);
 float bevel=fmaxf(.048f,.54f+city.deck*1.23f-.61f*city.avenue);
 float relief=fmaxf(.08f,1.f-.86f*works-.67f*groove-.69f*sat(links.x));
 float inlay=alloy*(.45f+1.33f*steel)*(.21f+city.glass);
 result=result*(.27f+.22f*fringe)+plating*(bevel*day*(.34f+1.84f*sat(c))*relief)
        +mix(pale,copper,borough)*(inlay*day*(.14f+sat(c)));
 result=result+(colour*(links.x*.65f*pin+links.z*.12f*pin)
     +mix(colour,pale,.28f)*links.y*(.12f+.58f*city.lamps)*sparkle
     +colour*(.14f+.61f*buildUp)*sparkle*(.32f*city.lamps+.28f*city.avenue)
     +mix(copper,pale,steel)*city.windows*(.55f+1.11f*buildUp))*litArea;
 result=metroSurface(city,result,footprint,sat(c));
 V yards=switchyard(sx,sz,footprint);
 result=result*(1-.82f*sat(yards.x))
          +v(.82f,.72f,.55f)*((.41f+1.24f*sat(c))*day*yards.y)
          +colour*(yards.z*(.18f+.46f*switchOn));
 result=cutMap(point,footprint,result,sat(c));
 float twilight=ease(.066f,.008f,c);
 if(twilight>0){
   auto grid=power::network(survey::chart(point),c,fine);
   V nightLights=nightWorks(grid,footprint,borough,fine);
   float demand=.49f+.32f*grid.homes+.14f*grid.depot;
   float spread=.13f+.21f*city.glass+.29f*city.density;
   V skyglow=mix(v(.049f,.084f,.143f),v(.168f,.071f,.023f),sat(1.2f-region));
   V newLight=result*demand+nightLights*(.52f+.35f*nodes)+skyglow*(.031f*spread*grid.homes);
   result=mix(result,newLight,twilight);
 }
 float sunset=ease(109,131,P.time);
 result=result+v(.053f,.114f,.172f)*(day*sunset*(.48f+borough)*ease(-.02f,.089f,c));
 result=result*(rgb(1)+v(.74f,.27f,.05f)*(sunset*peak(fabsf(c-.012f),17)));
 return result;
}
D V sky(V o,V d,float stars=1){
 float a=len(o+v(0,R,0))-R;
 float sunH=P.sun.y,lit=ease(-.24f,.078f,sunH),warm=ease(.42f,.015f,sunH);
 float g=1-dot(d,P.sun);
 V vacuum=space(d,g);
 V toward=v(1,.46f,.19f)*warm;
 V zen=mix(v(.058f,.21f,.48f),v(.042f,.073f,.177f),warm);
 V low=mix(v(.64f,.82f,1.03f),v(.67f,.23f,.092f),warm);
 float alt=dot(unit(o+v(0,1,0)*R),d);
 V atmo=mix(low,zen,ease(-.04f,.46f,alt))*(lit+.018f);
 float evening=ease(.31f,.09f,sunH);
 atmo=atmo+(rgb(.84f)+toward*3)*(peak(g,8)*(.25f-.17f*evening)
     +peak(g,118)*(.95f-.69f*evening)+peak(g,914)*.24f+ease(.00012f,.00007f,g)*26)*lit;
 if(d.y>.018f&&a<9000){
   V p=o+d*((9400-o.y)/d.y);
   V f=v((p.x+P.time*32)*.00013f,13.74f,p.z*.00057f+.0002f*p.x);
   float bank=noise(f*.156f);
   f.z+=1.75f*noise(f*.27f)+.52f*noise(f*.77f);
   float ice=ease(.44f,.84f,fbm(f)+.38f*(bank-.5f))*ease(.018f,.099f,d.y)*ease(9000,5850,a);
   V cirrus=mix(v(.94f,1.08f,1.17f),v(1.38f,.51f,.18f),evening);
   atmo=mix(atmo,cirrus*(.78f+peak(g,27))*lit,ice*.59f);
 }
 return mix(atmo,vacuum*stars,airlight::darkness(a));
}
#include "skyfield.cuh"
D V weather(V c,V o,V d,float t,float jitter,bool surface,float shutter,float& clear){
 c=troposphere(c,o,d,t,jitter,surface,shutter,clear);
 if(o.y>1070&&o.y<1960&&fabsf(o.x)<135&&t>1){
   for(int k=0;k<7;k++){
     V nozzle=steamOutlet(k);
     V centre=nozzle+v(-copysignf(8,nozzle.x),24,11);
     V r=centre-o;
     float depth=dot(r,d);
     if(depth<-58||depth>t+60||depth>475||dot(r,r)-depth*depth>3190)continue;
     float lo=fmaxf(0,depth-57),hi=fminf(depth+57,t);
     float ds=(hi-lo)/27.f,amount=0;
     for(int i=0;i<27;i++){
       V a=o+d*(lo+ds*(i+jitter))-nozzle;
       if(a.y<0||a.y>55)continue;
       float age=a.y*.083f;
       float drift=P.time-age+.8f*k;
       V bend=v(copysignf(1,nozzle.x)*(2.54f*age+.69f*sinf(drift)),0,-age*(1.12f+.51f*age));
       V q=a+bend;
       float width=2.3f+age*2.11f;
       float xz=(q.x*q.x+q.z*q.z)/(width*width);
       if(xz>4.1f)continue;
       V u=q*.107f-v(0,P.time*1.24f,k*11.f);
       float knots=.64f*noise(u)+.24f*noise(u*2.53f)+.12f*noise(u*6.13f);
       float puff=.68f+.32f*sinf(drift*2.68f);
       amount+=ease(.43f,.71f,knots)*puff*expf(-xz)*ease(47,5,a.y)*ease(0,3,a.y);
     }
     V mist=v(.29f,.349f,.358f);
     float fade=ease(1070,1320,o.y)*ease(1960,1730,o.y)*ease(468,216,depth);
     c=mix(c,mist,fade*(1-expf(-.112f*ds*amount)));
   }
 }
 if(o.y<115&&t>1){
   float ds=fminf(t,133.f)/33.f;
   V mist=rgb(0);float transmit=1;
   for(int i=0;i<33;i++){
     V p=o+d*(ds*(i+jitter));
     float drift=sinf(.26f*p.y+.71f*P.time);
     float lateral=fabsf(p.x)-29-6*drift;
     float along=fract((p.z+17*drift+13*(p.x>0))/73)-.5f;
     V q=p*.24f-v(0,P.time*.71f,0);
     float density=sat((noise(q*.46f)+.52f*noise(q*1.44f)+.2f*noise(q*3.4f)-.72f)*2);
     float ext=1-expf(-density*ds*.035f*expf(-lateral*lateral*.006f-36*along*along-.054f*fabsf(p.y)));
     V hue=mix(v(.16f,.48f,.64f),v(.71f,.24f,.114f),noise(p*.019f));
     if(p.y>6&&p.y<24&&fabsf(p.x)>6){
       bool left=p.x<0;
       V jet=p-v(left?-13.72f:13.72f,left?16.1f:17.2f,left?-79.18f:-29.18f);
       float age=jet.y*.24f;
       if(age>0&&age<1.38f){
         float u=pumpControl(P.time-age,left?-1:1).x/PI;
         float w=.32f+.76f*age;
         float r=(jet.x+(left?-2:2)*age+.49f*drift)/w;
         float z=(jet.z-1.6f*age)/w;
         float vapour=expf(-1.6f*(r*r+z*z))*ease(1.38f,.46f,age)*density;
         float pulse=.23f+.77f*ease(.62f,.97f,cosf(2*PI*u));
         float steam=1-expf(-ds*vapour*pulse*1.52f);
         hue=mix(hue,left?v(.79f,.51f,.31f):v(.32f,.63f,.78f),sat(steam/(ext+steam+.0001f)));
         ext=ext+(1-ext)*steam;
       }
     }
     if(P.time>92.75f&&P.time<96&&p.x>6&&p.x<16&&p.z>-37&&p.z<-25){
       V h=p-condenserBank();
       float age=h.y*.359f;
       if(age>0&&age<1.46f){
         float emitted=P.time-age;
         float gap=ease(condenserStrike(0)-.048f,condenserStrike(14),emitted);
         float wide=.79f+age*.604f;
         float falloff=(h.x-1.09f*age-.25f*drift)/wide;
         float k=(h.z-.76f*age+1.16f*(1-gap))/(.46f+gap+age*.31f);
         float mass=ease(1.46f,.21f,age)*gap*ease(94.46f,93.62f,emitted);
         float plume=noise(q*3.27f+v(0,-P.time*1.16f,1));
         float steam=1-expf(-ds*mass*ease(.24f,.73f,plume)*.724f*expf(-1.4f*(falloff*falloff+k*k)));
         hue=mix(hue,mix(v(.78f,.479f,.296f),v(.236f,.291f,.358f),sat(1.52f*age)),
                 steam/(ext+steam+.0001f));
         ext=ext+(1-ext)*steam;
       }
     }
     mist=mist+hue*(ext*transmit);transmit*=1-ext;
   }
   c=mix(c,c*transmit+mist,ease(115,38,o.y));
 }
 return c;
}



