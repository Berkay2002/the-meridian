#pragma once
namespace survey {
struct Stop:Site {
 Mesh& m;

 V point(float t,float s,float h)const{
   return routePoint(route,centre+t*scale,s*scale*side,h);
 }
 void bar(float start,float end,float left,float right,float lo,float hi,U mat){
   int spans=1+int((end-start)/1470);
   auto pair=[&](int i,int e){
     return point(mix(start,end,float(i)/spans),e?right:left,hi);
   };
   V a=pair(0,0),b=pair(0,1),y=Y*(hi-lo);
   m.quad(a,b,b-y,a-y,mat);
   for(int i=1;i<=spans;i++){
     V c=pair(i,0),d=pair(i,1);
     m.quad(a,b,d,c,mat);
     m.quad(a,c,c-y,a-y,mat);m.quad(b,d,d-y,b-y,mat);
     a=c;b=d;
   }
   m.quad(a,b,b-y,a-y,mat);
 }
 void platform(Dice d){
   m.seed=.17f;
   bar(-12400,10040,1460,4640,-210,1480,TRACKBED);
   bar(-4670,8000,-2380,-1470,-210,1250,WAREHOUSE);
   bar(-14300,12500,1150,1590,1130,1560,WAREHOUSE);
   for(int a=-14;a<=12;a+=2)bar(a*1000-140,a*1000+140,1320,1510,-110,1310,TRACKBED);
   bar(-10900,9600,1510,1720,1480,1610,TRANSFORMER);
   for(int j=0;j<7;j++){
     float u=(j-3)*2670;
     float height=1630+310*d();
     m.seed=.37f+.57f*d();
     bar(u-1130,u+1150,1820,3520,1320,height,DISTRICT);
     bar(u-1140,u+830,2250,2610,height-20,height+104,TRACKBED);
     bar(u-1140,u+830,2320,2440,height+30,height+154,RAILWAY);
     for(int k=0;k<4;k++){
       float t=u-990+480*k;
       bar(t,t+225,2720,3870,height-175,height+150,WAREHOUSE);
     }
     if(j%3==0)bar(u-510,u+420,3570,5330,0,2080,EXCHANGE);
   }
   for(int j=0;j<2;j++){
     float u=-3910+j*9270;
     m.seed=.75f-.31f*j;
     bar(u-430,u+430,-2600,2450,1600,2080,EXCHANGE);
     bar(u-78,u+124,-2430,2130,2010,2115,RAILWAY);
     for(int s:{-1,1}){
       float edge=s*2150.f;
       bar(u-790,u+790,edge-427,edge+427,-150,2310,DISTRICT);
       bar(u-380,u+390,edge-290,edge+290,2290,2670,WAREHOUSE);
     }
   }
   for(int j=0;j<23;j++){
     float s=4370+j*318;
     float t=256*j-6570;
     float z=350+487*d();
     m.seed=.29f+.37f*d();
     bar(t-4580,t+6510,s,s+241,-110,z,TRACKBED);
     bar(t-3890,t+6040,s+73,s+186,z-80,z+64,j%7==2?TRANSFORMER:WAREHOUSE);
   }
 }
 void slipway(Dice d){
   m.seed=.17f;
   bar(-8980,7750,1140,10860,-330,1720,TRACKBED);
   for(int j=0;j<2;j++){
     float x=j*4480+3410;
     float head=j?7280:5740;
     for(int s:{-1,1}){
       float edge=x+1810*s;
       m.seed=.49f+.31f*d();
       bar(-8440,head,edge-243,edge+243,1500,2120,WAREHOUSE);
       bar(-8120,head,edge-64,edge+83,2050,2200,TRANSFORMER);
       for(int i=0;i<8;i++){
         float z=-7490+i*1620;
         bar(z,z+470,edge-416,edge+384,1640,2180+910*d(),EXCHANGE);
       }
     }
     m.seed=.67f;
     bar(-7280,head-1600,x-670,x+670,1640,1920,DISTRICT);
     bar(-6200,head-2870,x-1390,x+1390,1860,2060,j?WAREHOUSE:DISTRICT);
     for(int i=0;i<8;i++){
       float k=-5380+i*1160;
       float width=1320+260*d();
       m.seed=.23f+.58f*d();
       bar(k,k+(j?271:870),x-width,x+width,1950,2180+470*d(),j?RAILWAY:WAREHOUSE);
     }
     bar(-6430,head-2270,x-119,x+133,1690,2680,TRACKBED);
     bar(-8240,-7120,x-2040,x+2040,1630,2740,WAREHOUSE);
   }
 }
 void basin(Dice d){
   m.seed=.201f;
   auto deck=[&](float a,float b,float inner,float outer,float y,float top,U mat){
     auto r=[&](float f,float dist){
       return point(cosf(f)*dist,9200+sinf(f)*dist,top);
     };
     V l0=r(a,inner),l1=r(b,inner),u0=r(a,outer),u1=r(b,outer),drop=Y*(top-y);
     m.quad(l0,u0,u1,l1,mat);
     m.quad(l0,l1,l1-drop,l0-drop,mat);m.quad(u0,u1,u1-drop,u0-drop,mat);
     m.quad(l0,u0,u0-drop,l0-drop,mat);m.quad(l1,u1,u1-drop,l1-drop,mat);
   };
   V hub=point(0,9200,0);
   m.drum(hub-Y*145,2130,6650*scale,6650*scale,TRACKBED,72);
   for(int j=0;j<96;j++){
     float step=2*PI/96,a=j*step;
     m.seed=.29f+.59f*d();
     deck(a,a+step,330,6440,1650,2080,TRACKBED);
     if(j%8==0)deck(a,a+step*.67f,1530,5500,2010,2160,RAILWAY);
     if((j+2)%24>3){
       deck(a,a+step,4830,7000,-87,2410,WAREHOUSE);
       deck(a,a+step,5180,5310,2380,2510,TRANSFORMER);
       deck(a,a+step,6160,6470,2370,2560,EXCHANGE);
       if(j%4==0)deck(a,a+step*1.72f,5520,7630,1790,2680+390*d(),DISTRICT);
     }
     if(j%24<18){
       deck(a,a+step,2880,3630,2010,2260,EXCHANGE);
       deck(a,a+step,3610,3790,2000,2210,RAILWAY);
     }
   }
   m.seed=.83f;
   m.drum(hub+Y*1600,792,1750*scale,1220*scale,DISTRICT,36);
   m.drum(hub+Y*2340,168,753*scale,753*scale,TRACKBED,36);
   for(int s:{-1,1}){
     bar(s*880-176,s*880+176,1520,6580,-47,2580,WAREHOUSE);
     bar(s*880-90,s*880+90,2090,5860,2410,2640,RAILWAY);
   }
 }
};
inline void terminals(Mesh& m){
 for(int i=0;i<stopCount;i++){
   Site site=stopSite(i);
   Stop stop{site,m};
   Dice d{site.seed};
   switch(site.kind){
     case StopKind::platform:stop.platform(d);break;
     case StopKind::basin:stop.basin(d);break;
     case StopKind::slipway:stop.slipway(d);break;
   }
 }
}
}
