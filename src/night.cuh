#pragma once
#include "power.h"
#include "spur_night.h"

D float luminousLine(float x,float width,float px){
 float halfwidth=width+.72f*px;
 return ease(halfwidth,0,fabsf(x))*width/halfwidth;
}
D float luminousStreet(float t,float width,float px){
 return luminousLine(fract(t+.5f)-.5f,width,px);
}
D V homeLights(V point,float footprint){
 constexpr float pitch=312000;
 float distance=len(v(point.x,0,point.z));
 if(distance>900000||point.y<-191000)return rgb(0);
 float px=footprint/pitch;
 V q=routeMap(point)/pitch,home=routeMap(rgb(0))/pitch;
 float dx=q.x-home.x,dz=q.z-home.z,avenues=0;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++){
   V end=junction(floorf(home.x)+i,floorf(home.z)+j);
   float ux=end.x-home.x,uz=end.y-home.z,span=ux*ux+uz*uz;
   if(span<.06f)continue;
   float along=sat((dx*ux+dz*uz)/span);
   float across=hypotf(dx-along*ux,dz-along*uz);
   float lamps=.3f+.7f*hash2(along*97,end.z*145);
   avenues+=(luminousLine(across,.0042f,px)*lamps+.14f*expf(-across*71)*lamps)*(1-.72f*along);
 }
 float angle=atan2f(dz,dx)/PI;
 float bent=hypotf(dx,dz)*(1+.07f*sinf(3*PI*angle+.8f)+.04f*sinf(5*PI*angle));
 float ring=luminousLine(bent-.27f,.0036f,px)*(.2f+.8f*hash2(angle*41+40,3));
 float web=0,knots=0;
 for(int k=0;k<2;k++){
   V streets=interchange(q.x*pitch,q.z*pitch,k?43000.f:93000.f,footprint,1);
   float reach=expf(-distance/(k?61000.f:158000.f));
   web+=(streets.x+.16f*streets.z)*reach;
   knots+=streets.y*reach;
 }
 float sparkle=.35f+1.3f*noise(point*.00019f+rgb(5));
 float centre=.75f*expf(-distance*distance/4.1e8f)*sparkle+.1f*expf(-distance/39000);
 V copper=v(1,.425f,.103f),white=v(1,.84f,.62f);
 return mix(copper,white,.45f)*(1.7f*avenues+.9f*ring)
       +mix(copper,white,expf(-distance/110000))*((3.4f*web+.8f*knots)*sparkle)+white*(2.3f*centre);
}
D V nightWorks(power::Supply feed,float footprint,float population,float windows){
 float px=footprint/power::spacing;
 float a=feed.x,b=feed.z,h=feed.seed;
 float theta=PI*(.02f+.92f*h),cs=cosf(theta),sn=sinf(theta);
 float x=a*cs-b*sn,z=a*sn+b*cs;
 float distance=feed.range;
 float quarter=ease(.63f,.19f,distance);
 float lead=ease(.72f,.24f,distance)*ease(.047f,.003f,px);
 float centre=expf(-39*distance*distance);
 float civic=ease(.28f,.78f,feed.industry);
 float amber=.64f+.31f*h;
 V pale=v(.655f,.857f,1.f),warm=v(1,.51f,.182f);
 V home=mix(warm,pale,ease(.38f,.76f,h+.33f*(population-.5f)));
 float px1=px*(8+3*h),px2=px*(13+5*feed.industry);
 float u=x*(8+3*h),w=z*(13+5*feed.industry);
 u+=.29f*(hash2(floorf(w*.5f),h*91)-.5f);
 float court=hash2(u,w),side=hash2(w+61,u+13);
 float light=ease(.24f,.86f,.49f*court+.51f*population+.21f*centre);
 float axial=luminousStreet(u,.038f,px1)*(.28f+.72f*side)*ease(.5f,.055f,px1);
 float lateral=luminousStreet(w,.046f,px2)*ease(.5f,.055f,px2);
 float landing=luminousStreet(3*w+.5f,.114f,px2*3)*ease(.13f,.29f,fract(u))
                *ease(.91f,.86f,fract(u))*ease(.23f,.028f,px2);
 float homes=(.27f*axial+.19f*lateral+.31f*landing*ease(.62f,.84f,court))*light;
 float occupancy=.24f+.76f*windows;
 V result=home*((homes*lead+.017f*centre+.008f*quarter*light)*occupancy*feed.homes);
 float radial=distance-(.061f+.109f*h);
 float edge=ease(.009f,.073f,feed.edge);
 float radialAngle=atan2f(z,x)/PI;
 float bank=ease(.26f,.62f,hash2(radialAngle*18+43,h*119));
 float ring=luminousLine(radial,.0049f,px)*(.33f+.67f*bank);
 ring+=luminousLine(radial-.017f,.0019f,px)*bank*ease(.36f,.79f,h);
 float row=luminousLine(z,.0048f,px)*ease(.53f,.12f,fabsf(x));
 float port=luminousLine(fabsf(z)-.021f,.0057f,px)*ease(.15f,.082f,fabsf(x))*
            (.34f+.66f*luminousStreet(x*36,.33f,px*36));
 float transfer=mix(.43f*row+.77f*port,.33f*row+.58f*ring,civic);
 float rail=luminousLine(feed.edge,.012f,px*1.6f)*ease(.36f,.73f,feed.industry);
 float diffuse=expf(-185*distance*distance)*(.023f+.047f*h);
 float infrastructure=(edge*transfer*lead+.084f*rail)*occupancy;
 result=result+mix(pale,v(1,.677f,.336f),amber)*
   ((infrastructure+diffuse)*(.23f+.77f*feed.depot)*(.52f+.48f*feed.industry));
 return result;
}
D float carriageways(V p,V up,float px,float shutter){
 constexpr float scan=1500,mast=24;
 float room[4];
 for(int k=0;k<4;k++){
   V course=k<2?v(survey::cs,0,-survey::sn):v(survey::sn,0,survey::cs);
   if(k&1)course=-course;
   Face wall{};float reach=scan;
   bool built=trace(p+up*mast,unit(course-up*dot(course,up)),wall,reach,shutter);
   room[k]=built?fminf(reach,scan):scan;
 }
 int axis=room[0]+room[1]<room[2]+room[3]?0:2;
 float breadth=room[axis]+room[axis+1],kerb=fminf(room[axis],room[axis+1]);
 float soft=42+.7f*px;
 float edge=expf(-kerb/soft)*42/soft;
 float median=luminousLine(.5f*fabsf(room[axis]-room[axis+1]),24,px);
 float lanes=luminousStreet(kerb/134.f,.09f,px/134.f);
 float resolved=ease(1.2f,4.8f,breadth/px);
 return mix(.5f,1.f,resolved)*mix(1.f,.34f+1.02f*edge+.62f*median+.5f*lanes,ease(150,520,breadth));
}
D float lampHour(V up,float climb){
 return ease(.13f,-.002f,dot(up,P.sun))*ease(420000,160000,climb);
}
D V lampColour(V p,float px){
 V plan=v(p.x,0,p.z);
 float ward=noise(plan*.00023f+v(17,4,63)),hue=noise(plan*.00011f+v(3,57,21));
 float kiosks=noise(plan*.0041f+v(8,1,5));
 float busy=.42f+1.16f*ease(.3f,.7f,ward);
 busy*=mix(1.f,.45f+1.1f*kiosks,ease(110,30,px));
 return mix(v(1,.47f,.15f),v(.93f,.72f,.5f),.7f*ease(.52f,.74f,hue))*busy;
}
D V facadeGlow(V p,V up,float altitude,float roof,float px,float climb){
 float hour=lampHour(up,climb);
 if(hour<=0||p.x*p.x+p.z*p.z>1260000.f*1260000.f)return rgb(0);
 float h=fmaxf(0,altitude),reach=90+.45f*px;
 float foot=.54f*mix(1.f,.78f,ease(40,120,px))*90/reach;
 return lampColour(p,px)*((foot*expf(-h/reach)+.06f*expf(-h/450.f))*(1-roof)*hour);
}
D V streetGlow(V p,V up,float px,float climb,float shutter){
 float hour=lampHour(up,climb),range=hypotf(p.x,p.z);
 if(hour<=0||range>1260000)return rgb(0);
 float level=.4f*carriageways(p,up,px,shutter);
 V chart=survey::chart(p);
 level*=mix(.3f,1.f,ease(0,300,survey::spur::clear(chart)));
 level+=survey::spur::forecourt(chart,px);
 if(range<46000){
   float stretch=ease(.34f,.66f,noise(v(p.x,0,p.z)*.00083f+v(2,9,41)));
   level+=.34f*luminousLine(survey::quarter(p.x,p.z).edge,36,px)*(.12f+.88f*stretch);
 }
 return lampColour(p,px)*(level*hour);
}
