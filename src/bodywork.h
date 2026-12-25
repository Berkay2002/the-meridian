#pragma once
#include "coachwork.h"

namespace coachwork {
inline Kind haulage(float seed){
 return seed<.12f||seed>.8f?Hauler:seed<.35f?Coach:seed<.6f?Flatbed:Tanker;
}
struct Bodywork : Fittings {
 struct Cut{float z,w,lo,hi,bevel,x=0;};
 struct Coat{U roof,edge,flank,belly;};
 bool fine;
 float pick(int n)const{return rnd(U(m.seed*16777216)*37u+U(n));}
 V corner(Cut q,int i)const{
    i&=7;
    float side=i<3||i==7?1.f:-1.f;
    bool flank=i==0||i==1||i==4||i==5;
    float h=i==0||i==5?q.lo+q.bevel:i==1||i==4?q.hi-q.bevel:i==2||i==3?q.hi:q.lo;
    return pos(q.x+side*(flank?q.w:q.w-q.bevel),h,q.z);
 }
 void shell(Cut a,Cut b,Coat c){
    U mats[]={c.flank,c.edge,c.roof,c.edge,c.flank,c.belly,c.belly,c.belly};
    for(int i=0;i<8;i++)m.quad(corner(a,i),corner(a,i+1),corner(b,i+1),corner(b,i),mats[i]);
 }
 void lid(Cut q,U mat){
    for(int i=1;i<7;i++)m.tri(corner(q,0),corner(q,i),corner(q,i+1),mat);
 }
 void crate(float z0,float z1,float w,float lo,float hi,float bevel,Coat c,U ends,float x0=0){
    Cut a{z0,w,lo,hi,bevel,x0},b{z1,w,lo,hi,bevel,x0};
    shell(a,b,c);lid(a,ends);lid(b,ends);
 }
 void rail(float a,float b,float z0,float z1,float drop,int posts,float r,U mat){
    line(pos(a,b,z0),pos(a,b,z1),r,mat,6);
    for(int j=0;j<posts;j++){
       float q=mix(z0,z1,(j+.5f)/posts);
       line(pos(a,b,q),pos(a,b-drop,q),r,mat,6);
    }
 }
 void twin(float a,float b,float c,float h,float l){
    if(fine)for(float q:{-.115f,.115f})plate(a+q,b,c,.15f,h,l,WARM);
    else plate(a,b,c,.38f,h,l,WARM);
 }
 void vent(float a,float b,float c,float r){
    line(pos(a,b,c),pos(a,b+.084f,c),r,HULL,18);
    line(pos(a,b+.08f,c),pos(a,b+.096f,c),r*.84f,INK,18);
    for(int j=0;j<5;j++){
       float q=j*2*PI/5+.31f;
       bar(pos(a+cosf(q)*r*.2f,b+.102f,c+sinf(q)*r*.2f),pos(a+cosf(q)*r*.8f,b+.102f,c+sinf(q)*r*.8f),r*.17f,ALLOY);
    }
    line(pos(a,b+.09f,c),pos(a,b+.122f,c),r*.24f,BRASS,10);
 }
};
struct Runabout : Bodywork {
 void cabin(bool estate,U top){
    float back=estate?-2.03f:-1.58f,peak=estate?-1.71f:-.71f;
    Cut roof[]={{back,estate?.71f:.6f,.19f,estate?.4f:.3f,.05f},{peak,.75f,.19f,.73f,.17f},{.07f,.74f,.19f,.75f,.17f},{1.37f,.57f,.1f,.21f,.04f}};
    shell(roof[0],roof[1],{WINDSCREEN,BODY,WINDSCREEN,INK});
    shell(roof[1],roof[2],{top,top,WINDSCREEN,INK});
    shell(roof[2],roof[3],{WINDSCREEN,BODY,WINDSCREEN,INK});
    lid(roof[0],INK);
    if(fine)for(int s:{-1,1}){
       int posts=estate?3:1;
       for(int j=0;j<posts;j++){
          float q=estate?-1.67f+.81f*j:-.31f;
          bar(pos(s*.752f,.21f,q),pos(s*.752f,.57f,q),.071f,top);
       }
       if(estate)rail(s*.57f,.785f,-1.63f,-.04f,.05f,3,.018f,ALLOY);
    }
 }
 void sponson(int s,bool broad){
    float x=s*1.03f,w=broad?.4f:.21f,c=broad?s*1.08f:x;
    Cut pod[]={{-2.31f,.2f,-.23f,.16f,.06f,x},{-1.41f,w,-.27f,.19f,.08f,c},{.52f,w,-.25f,.13f,.07f,c},{1.83f,.07f,-.13f,.02f,.03f,s*.97f}};
    Coat paint{LACQUER,LACQUER,HULL,INK};
    for(int j=0;j<3;j++)shell(pod[j],pod[j+1],paint);
    lid(pod[0],INK);lid(pod[3],HULL);
    plate(x,-.035f,-2.335f,.41f,.37f,.07f,ALLOY);
    plate(x,-.035f,-2.379f,.35f,.29f,.06f,INK);
    plate(s*1.02f,-.037f,-2.42f,.27f,.12f,.043f,ENGINE);
    if(broad)plate(s*1.31f,.015f,1.28f,.13f,.075f,.09f,WARM);
    if(!fine)return;
    for(float h:{-.127f,.053f})plate(x,h,-2.43f,.33f,.027f,.09f,HULL);
    for(float q:{-1.33f,.36f})plate(s*.93f,-.03f,q,.3f,.17f,.31f,HULL);
    float edge=c+s*(w+.006f);
    for(int j=0;j<5;j++)plate(edge,-.05f,-1.21f+.19f*j,.03f,.17f,.085f,INK);
    plate(edge,-.05f,.17f,.026f,.13f,.51f,BODY);
    plate(c,.176f,-.43f,w*1.13f,.02f,.72f,INK);
    for(int j=0;j<3;j++)plate(c,.189f,-.67f+.24f*j,w*1.02f,.022f,.09f,ALLOY);
 }
 void build(){
    bool estate=m.seed<.42f,finned=m.seed>.58f,badge=!finned&&pick(3)>.61f;
    Cut hull[]={{-2.24f,.83f,-.27f,.2f,.08f},{-1.52f,.95f,-.31f,.31f,.11f},{.51f,.93f,-.31f,.25f,.11f},{1.84f,.69f,-.25f,.13f,.09f},{2.86f,.41f,-.15f,.03f,.06f}};
    for(int j=0;j<4;j++){
       U side=j==3?LACQUER:BODY;
       shell(hull[j],hull[j+1],{BODY,BODY,side,INK});
    }
    lid(hull[0],INK);lid(hull[4],HULL);
    cabin(estate,pick(4)>.46f?LACQUER:BODY);
    plate(0,.13f,-2.26f,1.45f,.17f,.07f,INK);
    plate(0,-.13f,-2.27f,1.19f,.15f,.09f,HULL);
    for(int s:{-1,1}){
       plate(s*.439f,.14f,-2.31f,m.seed>.74f?.41f:.3f,.057f,.054f,TAIL);
       plate(s*.39f,.03f,2.45f,.33f,.11f,.41f,INK);
       plate(s*.39f,.045f,2.62f,.27f,.069f,.14f,WARM);
       sponson(s,estate);
       if(finned){
          Cut fin[]={{-2.4f,.05f,.13f,.61f,.03f,s*1.42f},{-1.31f,.045f,.02f,.13f,.03f,s*1.1f}};
          shell(fin[0],fin[1],{LACQUER,LACQUER,BODY,INK});lid(fin[0],INK);
          plate(s*1.47f,.61f,-2.39f,.09f,.09f,.26f,RED);
       }
       if(!fine)continue;
       for(float q:{-1.12f,.27f})plate(s*.947f,.01f,q,.022f,.41f,.025f,INK);
       plate(s*.951f,.09f,-.93f,.026f,.032f,.19f,ALLOY);
       bar(pos(s*.73f,.31f,.61f),pos(s*.93f,.36f,.53f),.031f,INK);
       plate(s*.97f,.37f,.51f,.15f,.1f,.07f,BODY);
       plate(s*.41f,.253f,1.13f,.24f,.05f,.51f,INK);
       for(int j=0;j<4;j++)plate(s*.41f,.26f,.94f+.125f*j,.21f,.055f,.05f,HULL);
       bar(pos(s*.08f,.28f,1.31f),pos(s*.37f,.47f,.76f),.021f,INK);
       plate(s*.56f,-.19f,-2.29f,.05f,.13f,.15f,ALLOY);
    }
    if(badge){
       plate(0,.78f,-.33f,.53f,.02f,.17f,INK);
       plate(0,.8f,-.33f,.47f,.02f,.13f,WARM);
    }
    if(!fine)return;
    plate(0,-.1f,-2.327f,.39f,.09f,.03f,BRASS);
    plate(0,-.09f,2.87f,.47f,.07f,.05f,INK);
    if(!estate)for(int j=0;j<5;j++)plate(0,.273f-.018f*j,-1.74f-.095f*j,.93f,.031f,.047f,j%2?ALLOY:INK);
    for(int j=0;j<5;j++)plate(0,-.335f,-1.17f+.41f*j,.67f,.06f,.21f,j%2?HULL:ALLOY);
    for(int s:{-1,1})line(pos(s*.52f,-.34f,-1.93f),pos(s*.43f,-.31f,1.21f),.047f,ALLOY,6);
 }
};
struct Tug : Bodywork {
 void cabSide(int s,float z0,float z1,float y0,float y1,float lift,U mat){
    auto at=[&](float c,float b){return pos(s*(mix(1.404f,1.866f,(c-3.21f)/1.55f)+lift),b,c);};
    m.quad(at(z0,y0),at(z1,y0),at(z1,y1),at(z0,y1),mat);
 }
 void fender(int s){
    plate(s*2.21f,0,-.8f,.18f,.35f,12.2f,INK);
    for(float b:{-.2f,.2f})plate(s*2.25f,b,-.8f,.21f,.055f,12.2f,b>0?BRASS:ALLOY);
    for(int j=0;j<6;j++)plate(s*2.28f,0,-5.975f+1.67f*j,.17f,.25f,1.01f,j%2?LACQUER:BODY);
 }
 void deck(int s){
    line(pos(s*2.29f,.31f,-6.2f),pos(s*2.29f,.31f,2.9f),.049f,BRASS);
    for(int j=0;j<5;j++){
       float c=-4.305f+1.67f*j;
       if(j%3==0){
          plate(s*2.02f,.52f,c,.3f,.47f,1.31f,BODY);
          plate(s*2.176f,.52f,c,.03f,.36f,1.19f,INK);
          plate(s*2.19f,.52f,c,.03f,.29f,1.11f,BODY);
          plate(s*2.21f,.59f,c,.05f,.05f,.47f,BRASS);
       }else if(j%3==1){
          plate(s*2.f,.52f,c,.26f,.47f,1.31f,INK);
          for(int k=0;k<4;k++)plate(s*2.12f,.36f+.107f*k,c,.09f,.049f,1.23f,ALLOY);
       }else{
          line(pos(s*2.05f,.53f,c-.63f),pos(s*2.05f,.53f,c+.63f),.22f,LACQUER,16);
          for(float q:{-.41f,.41f})line(pos(s*2.05f,.53f,c+q-.07f),pos(s*2.05f,.53f,c+q+.07f),.24f,ALLOY,16);
       }
    }
    for(float q:{-4.3f,-1.7f,.9f})line(pos(s*1.95f,1.44f,q-.16f),pos(s*1.95f,1.44f,q+.16f),.628f,INK,24);
 }
 void skirt(int s){
    for(int j=0;j<8;j++){
       float c=-5.54f+1.53f*j;
       if(j%2)for(int k=-1;k<=1;k++)plate(s*1.91f,-.57f+.087f*k,c,.07f,.043f,1.27f,ALLOY);
       else{
          plate(s*1.905f,-.57f,c,.05f,.27f,1.31f,BODY);
          plate(s*1.94f,-.62f,c,.03f,.05f,.61f,INK);
       }
    }
    line(pos(s*2.02f,-.41f,-6.3f),pos(s*2.02f,-.41f,5.3f),.063f,LACQUER);
 }
 void door(int s){
    cabSide(s,3.7f,4.59f,.7f,1.43f,.012f,INK);
    cabSide(s,3.76f,4.53f,.75f,1.38f,.026f,LACQUER);
    cabSide(s,3.85f,4.44f,1.09f,1.32f,.039f,WINDSCREEN);
    cabSide(s,3.85f,4.44f,.8f,.93f,.039f,BODY);
    plate(s*2.f,.33f,4.15f,.36f,.06f,1.07f,ALLOY);
    for(float q:{3.63f,4.67f})line(pos(s*1.98f,.41f,q),pos(s*1.98f,1.53f,q),.031f,BRASS,6);
 }
 void build(){
    for(int s:{-1,1}){fender(s);deck(s);skirt(s);door(s);}
 }
};
struct Haulage : Bodywork {
 void running(bool tanker){
    cargo(false,tanker,fine);
    Cut keel[]={{-6.71f,1.39f,-.36f,.2f,.1f},{-5.7f,1.8f,-.63f,.44f,.13f},{5.62f,1.78f,-.58f,.4f,.13f},{7.16f,1.18f,-.24f,.3f,.11f}};
    shell(keel[0],keel[1],{HULL,INK,INK,INK});
    shell(keel[1],keel[2],{HULL,ALLOY,INK,INK});
    shell(keel[2],keel[3],{HULL,HULL,HULL,INK});
    lid(keel[3],INK);
    int turn=int(4*pick(1));
    for(int s:{-1,1}){
       float w=s*1.37f;
       Cut pod[]={{-7.1f,.565f,-.44f,.45f,.13f,w},{-6.02f,.59f,-.47f,.49f,.16f,w},{-5.2f,.36f,-.3f,.42f,.12f,s*1.52f}};
       shell(pod[0],pod[1],{LACQUER,LACQUER,HULL,INK});
       shell(pod[1],pod[2],{LACQUER,HULL,HULL,INK});
       lid(pod[2],INK);
       plate(s*1.94f,.02f,-6.56f,.09f,.3f,.61f,ALLOY);
       for(int j=0;j<5;j++){
          float a=j*2.08f-5.73f+(j==0?.32f:0),l=j==0?1.31f:1.78f;
          int unit=(j+turn+(s>0?1:0))%4;
          if(unit==2&&fine){
             line(pos(s*1.77f,-.11f,a-.45f*l),pos(s*1.77f,-.11f,a+.45f*l),.291f,ALLOY,14);
             for(float q:{-.29f,.29f})line(pos(s*1.77f,-.11f,a+q*l-.05f),pos(s*1.77f,-.11f,a+q*l+.05f),.318f,INK,14);
             line(pos(s*1.8f,.13f,a),pos(s*1.8f,.26f,a),.09f,BRASS);
          }else{
             plate(s*1.88f,-.09f,a,.21f,.55f,l,unit==1?INK:unit==3?HULL:BODY);
             if(unit==1){
                int slats=fine?8:4;
                for(int k=0;k<slats;k++)plate(s*1.99f,-.09f,a+l*((k+.5f)/slats-.5f)*.9f,.06f,.43f,l*.41f/slats,ALLOY);
             }else if(fine){
                plate(s*1.989f,-.09f,a-.02f,.03f,.41f,l*.78f,unit==3?INK:LACQUER);
                plate(s*2.004f,-.09f,a-.02f,.03f,.33f,l*.71f,unit==3?HULL:BODY);
                for(float q:{-.23f,.23f})plate(s*2.03f,-.02f,a+q*l,.05f,.06f,.21f,unit==3?BRASS:ALLOY);
             }
          }
          plate(s*2.09f,.271f,a+.52f,.072f,.105f,.37f,WARM);
          if(!fine)continue;
          plate(s*2.03f,.271f,a+.52f,.11f,.19f,.52f,INK);
          plate(s*1.91f,.31f,a-.31f,.17f,.115f,1.09f,ALLOY);
       }
       plate(s*1.29f,.07f,7.12f,.47f,.21f,.3f,INK);
       twin(s*1.29f,.07f,7.15f,.13f,.31f);
    }
    plate(0,-.03f,7.17f,2.05f,.25f,.19f,HULL);
    if(fine)for(int s:{-1,1}){
       plate(s*.62f,-.05f,7.27f,.31f,.11f,.06f,BRASS);
       plate(s*.97f,-.03f,7.268f,.09f,.23f,.05f,LACQUER);
    }
 }
 void tail(float top){
    plate(0,.53f,-6.86f,2.05f,.4f,.31f,INK);
    int bars=fine?9:5;
    for(int j=0;j<bars;j++)plate((j-.5f*(bars-1))*1.79f/bars,.53f,-7.03f,1.03f/bars,.27f,.05f,j%2?LACQUER:ALLOY);
    for(int s:{-1,1}){
       plate(s*1.44f,.5f*(top+.71f),-6.83f,.36f,top-.71f,.2f,HULL);
       plate(s*1.44f,top-.3f,-6.945f,.23f,.43f,.07f,RED);
       plate(s*1.44f,top-.71f,-6.945f,.23f,.17f,.07f,WARM);
       if(fine)plate(s*1.44f,top-.05f,-6.88f,.42f,.07f,.23f,INK);
    }
 }
 void cab(){
    Cut sill[]={{3.32f,1.75f,.33f,1.13f,.09f},{5.84f,1.78f,.29f,1.11f,.09f},{7.05f,1.47f,.27f,.83f,.14f}};
    shell(sill[0],sill[1],{BODY,BODY,BODY,INK});
    shell(sill[1],sill[2],{BODY,LACQUER,LACQUER,INK});
    lid(sill[0],HULL);lid(sill[2],LACQUER);
    Cut house[]={{3.42f,1.53f,1.09f,1.93f,.21f},{4.1f,1.66f,1.09f,2.f,.2f},{5.19f,1.66f,1.09f,1.99f,.19f},{6.6f,1.37f,1.03f,1.14f,.04f}};
    shell(house[0],house[1],{BODY,BODY,BODY,INK});
    shell(house[1],house[2],{BODY,BODY,WINDSCREEN,INK});
    shell(house[2],house[3],{WINDSCREEN,WINDSCREEN,WINDSCREEN,INK});
    lid(house[0],HULL);
    Cut visor[]={{4.96f,1.6f,1.95f,2.06f,.03f},{5.63f,1.5f,1.8f,1.88f,.02f}};
    shell(visor[0],visor[1],{LACQUER,LACQUER,LACQUER,INK});lid(visor[1],INK);
    Cut wing[]={{3.21f,1.46f,1.94f,2.32f,.13f},{4.78f,1.1f,1.97f,2.05f,.03f}};
    shell(wing[0],wing[1],{BODY,LACQUER,LACQUER,INK});lid(wing[0],INK);
    bar(pos(0,1.98f,5.2f),pos(0,1.15f,6.61f),.062f,INK);
    for(int s:{-1,1}){
       bar(pos(s*1.47f,1.98f,5.19f),pos(s*1.33f,1.15f,6.6f),.105f,BODY);
       bar(pos(s*1.66f,1.79f,5.19f),pos(s*1.37f,1.09f,6.6f),.081f,BODY);
       plate(s*1.655f,1.45f,5.17f,.06f,.72f,.1f,BODY);
       plate(s*1.15f,.55f,6.98f,.52f,.31f,.21f,INK);
       twin(s*1.15f,.55f,7.079f,.17f,.05f);
       line(pos(s*1.43f,.42f,3.08f),pos(s*1.43f,2.13f,3.08f),.105f,ALLOY,fine?10:6);
       if(!fine)continue;
       line(pos(s*1.43f,2.12f,3.08f),pos(s*1.43f,2.27f,2.97f),.09f,INK,10);
       bar(pos(s*1.66f,1.66f,5.29f),pos(s*1.98f,1.71f,5.54f),.05f,INK);
       plate(s*2.f,1.52f,5.58f,.17f,.47f,.11f,HULL);
       plate(s*2.f,1.52f,5.521f,.13f,.39f,.02f,WINDSCREEN);
       for(float q:{4.02f,5.41f})plate(s*1.768f,.72f,q,.035f,.69f,.042f,INK);
       plate(s*1.768f,.4f,4.71f,.035f,.042f,1.37f,INK);
       plate(s*1.79f,.94f,4.23f,.05f,.055f,.27f,ALLOY);
       plate(s*1.88f,.13f,4.71f,.27f,.06f,1.02f,ALLOY);
       line(pos(s*1.72f,1.2f,3.94f),pos(s*1.72f,1.86f,3.94f),.032f,ALLOY,6);
       plate(s*1.43f,1.19f,3.07f,.27f,.79f,.26f,INK);
       for(int j=0;j<3;j++)plate(s*(.31f+.4f*j),2.085f,5.03f,.19f,.075f,.14f,WARM);
    }
    plate(0,.55f,7.06f,1.48f,.41f,.09f,INK);
    for(int j=0;j<4;j++)plate(0,.4f+.1f*j,7.112f,1.39f,.045f,.05f,ALLOY);
    if(!fine)return;
    plate(0,.97f,6.47f,1.02f,.06f,.62f,HULL);
    for(int j=-3;j<=3;j++)plate(j*.13f,1.f,6.47f,.05f,.04f,.53f,INK);
    for(int s:{-1,1})bar(pos(s*.11f,1.2f,6.57f),pos(s*.71f,1.6f,5.93f),.034f,INK);
 }
 void vanBody(){
    float lo=.47f,hi=2.17f,w=1.95f;
    for(int k=0;k<3;k++){
       float rear=-6.57f+3.2f*k,fore=rear+3.05f,mid=.5f*(rear+fore);
       crate(rear,fore,w,lo,hi,.17f,{BODY,LACQUER,BODY,INK},HULL);
       if(k<2)crate(fore,fore+.15f,w-.09f,lo+.07f,hi-.08f,.14f,{INK,INK,INK,INK},INK);
       plate(0,hi+.018f,mid,.66f,.055f,2.81f,INK);
       for(int s:{-1,1}){
          plate(s*w,lo+.15f,mid,.1f,.15f,2.97f,ALLOY);
          for(float q:{rear+.09f,fore-.09f})plate(s*(w-.01f),.5f*(lo+hi),q,.1f,hi-lo-.31f,.17f,ALLOY);
          plate(s*1.08f,hi+.01f,mid,.13f,.07f,2.93f,HULL);
          if(!fine)continue;
          int door=pick(2)>.5f?1:-1;
          if(k==1&&s==door){
             plate(s*(w+.012f),1.27f,mid,.05f,1.23f,1.76f,INK);
             for(int j:{-1,1})plate(s*(w+.034f),1.27f,mid+.43f*j,.05f,1.13f,.79f,LACQUER);
             for(int j:{-1,1})line(pos(s*(w+.08f),.79f,mid+.13f*j),pos(s*(w+.08f),1.69f,mid+.13f*j),.029f,ALLOY,6);
             plate(s*(w+.07f),1.95f,mid,.09f,.07f,1.97f,ALLOY);
          }else for(int j=0;j<5;j++)plate(s*(w+.004f),1.32f,rear+.51f+.51f*j,.06f,1.21f,.15f,BODY);
          for(int j=0;j<3;j++)plate(s*(w-.05f),hi-.07f,rear+.43f+1.1f*j,.16f,.12f,.26f,BRASS);
       }
       if(!fine)continue;
       for(int s:{-1,1})rail(s*.39f,hi+.138f,rear+.21f,fore-.21f,.13f,4,.022f,ALLOY);
       if(k==1)for(int s:{-1,1})vent(s*1.51f,hi-.004f,mid,.3f);
       else for(int s:{-1,1}){
          plate(s*1.5f,hi+.02f,mid+.41f*(k-1),.55f,.06f,.94f,INK);
          plate(s*1.5f,hi+.041f,mid+.41f*(k-1),.48f,.06f,.86f,k==0?ALLOY:LACQUER);
          plate(s*1.5f,hi+.08f,mid+.41f*(k-1)-.29f,.21f,.05f,.07f,BRASS);
       }
    }
    for(int s:{-1,1}){
       plate(s*.63f,1.3f,-6.6f,1.17f,1.37f,.07f,INK);
       plate(s*.63f,1.3f,-6.633f,1.07f,1.27f,.05f,BODY);
       for(float q:{.36f,.87f}){
          line(pos(s*q,.69f,-6.69f),pos(s*q,1.91f,-6.69f),.03f,ALLOY,6);
          plate(s*q,1.13f,-6.71f,.09f,.21f,.05f,BRASS);
       }
       if(fine)for(int j=0;j<3;j++)plate(s*1.21f,.83f+.47f*j,-6.665f,.19f,.09f,.06f,ALLOY);
    }
    crate(3.02f,3.31f,1.34f,.63f,1.83f,.11f,{HULL,HULL,HULL,INK},INK);
 }
 void tank(){
    float b=1.42f,w=1.57f,h=1.13f;
    int n=fine?28:16;
    auto ring=[&](float c,float k,int i,float grow=0){
       float q=(i+.5f)*2*PI/n;
       return pos(cosf(q)*(w*k+grow),b+sinf(q)*(h*k+grow),c);
    };
    auto hoop=[&](float c,float k,float d,float l,U mat,float grow=0,float swell=0){
       for(int i=0;i<n;i++)m.quad(ring(c,k,i,grow),ring(c,k,i+1,grow),ring(d,l,i+1,swell),ring(d,l,i,swell),mat);
    };
    auto barrel=[&](float c,float d){
       for(int i=0;i<n;i++){
          float up=sinf((i+1)*2*PI/n);
          U mat=up<-.36f?HULL:up<.02f?LACQUER:BODY;
          m.quad(ring(c,1,i),ring(c,1,i+1),ring(d,1,i+1),ring(d,1,i),mat);
       }
    };
    float rear=-6.21f,fore=2.89f;
    for(int e:{-1,1}){
       float at=e<0?rear:fore;
       hoop(at,1,at+.21f*e,.9f,ALLOY);
       hoop(at+.21f*e,.9f,at+.38f*e,.64f,ALLOY);
       hoop(at+.38f*e,.64f,at+.46f*e,.001f,HULL);
       hoop(at-.1f*e,1,at-.1f*e,1,INK,0,.052f);
       hoop(at-.1f*e,1,at+.03f*e,1,INK,.052f,.052f);
       hoop(at+.03f*e,1,at+.06f*e,.97f,INK,.052f,0);
    }
    for(int k=0;k<3;k++){
       float a=rear+k*3.04f,d=a+3.02f;
       barrel(a,d);
       if(k){
          hoop(a-.17f,1,a-.17f,1,INK,0,.056f);
          hoop(a-.17f,1,a+.17f,1,ALLOY,.056f,.056f);
          hoop(a+.17f,1,a+.17f,1,INK,.056f,0);
          for(int s:{-1,1})plate(s*(w+.03f),b+.05f,a,.11f,.31f,.21f,BRASS);
       }
       float mid=.5f*(a+d);
       plate(0,b+h+.012f,mid,.71f,.07f,2.67f,INK);
       line(pos(0,b+h,mid),pos(0,b+h+.143f,mid),.33f,HULL,fine?16:8);
       line(pos(0,b+h+.14f,mid),pos(0,b+h+.183f,mid),.26f,BRASS,fine?16:8);
       for(int s:{-1,1}){
          Cut foot[]={{mid-.27f,.31f,.38f,.93f,.04f,s*1.09f},{mid+.27f,.31f,.38f,.93f,.04f,s*1.09f}};
          shell(foot[0],foot[1],{INK,INK,HULL,INK});lid(foot[0],HULL);lid(foot[1],HULL);
          if(fine){
             rail(s*.43f,b+h+.211f,mid-1.28f,mid+1.28f,.2f,4,.025f,ALLOY);
             plate(s*.12f,b+h+.196f,mid,.05f,.04f,.31f,ALLOY);
             for(float q:{-.93f,.93f})line(pos(s*.43f,b+h-.03f,mid+q),pos(s*.98f,b+.83f*h,mid+q),.035f,HULL,6);
          }
       }
    }
    for(int s:{-1,1}){
       line(pos(s*1.61f,.76f,-5.93f),pos(s*1.61f,.76f,-1.61f),.085f,s>0?BRASS:ALLOY,10);
       line(pos(s*1.61f,.76f,-1.61f),pos(s*1.52f,.5f,-1.34f),.085f,INK,10);
       if(!fine)continue;
       for(int j=0;j<4;j++)line(pos(s*1.61f,.76f,-5.46f+1.13f*j),pos(s*1.61f,.76f,-5.33f+1.13f*j),.13f,INK,10);
       plate(s*1.74f,.66f,.31f,.37f,.49f,1.13f,HULL);
       plate(s*1.932f,.66f,.31f,.03f,.37f,1.f,INK);
       for(int j=-1;j<=1;j++)line(pos(s*1.93f,.66f,.31f+.31f*j),pos(s*2.02f,.66f,.31f+.31f*j),.109f,j?ALLOY:BRASS,12);
       for(int j=0;j<7;j++)plate(s*.67f,.77f+.25f*j,-6.67f,.05f,.05f,.05f,ALLOY);
    }
    plate(-.49f,1.43f,-6.72f,.045f,1.73f,.06f,ALLOY);
    plate(-.89f,1.43f,-6.72f,.045f,1.73f,.06f,ALLOY);
    for(int j=0;j<7;j++)plate(-.69f,.71f+.25f*j,-6.72f,.41f,.045f,.05f,ALLOY);
    line(pos(.58f,1.36f,-6.57f),pos(.58f,1.36f,-6.79f),.27f,HULL,14);
    line(pos(.58f,1.36f,-6.78f),pos(.58f,1.36f,-6.81f),.19f,BRASS,14);
    crate(3.18f,3.31f,1.34f,.63f,1.83f,.05f,{HULL,HULL,HULL,INK},INK);
 }
 void container(float rear,float fore,float hi){
    float w=1.73f,lo=.71f,mid=.5f*(rear+fore),l=fore-rear;
    crate(rear,fore,w,lo,hi,.05f,{BODY,BODY,BODY,INK},BODY);
    for(int s:{-1,1})for(float q:{rear+.07f,fore-.07f})plate(s*(w-.05f),.5f*(lo+hi),q,.19f,hi-lo+.05f,.21f,HULL);
    for(int s:{-1,1})for(float y:{lo+.05f,hi-.05f})plate(s*(w-.02f),y,mid,.13f,.13f,l-.21f,HULL);
    plate(0,hi+.031f,mid,.37f,.063f,l-.27f,INK);
    if(!fine)return;
    int ribs=9;
    for(int j=0;j<ribs;j++){
       float q=rear+l*(j+.5f)/ribs;
       for(int s:{-1,1})plate(s*(w+.011f),.5f*(lo+hi),q,.07f,hi-lo-.24f,.135f,BODY);
       plate(0,hi+.014f,q,2.94f,.055f,.135f,BODY);
    }
    for(float q:{rear-.03f,fore+.03f})for(int s:{-1,1})for(float a:{.29f,1.01f}){
       line(pos(s*a,lo+.1f,q),pos(s*a,hi-.09f,q),.032f,ALLOY,6);
       plate(s*a,mix(lo,hi,.4f),q,.18f,.09f,.09f,BRASS);
    }
 }
 void tarpaulin(float rear,float fore,float hi){
    float l=fore-rear;
    Cut hump[]={{rear,1.61f,.66f,.66f+.51f*(hi-.66f),.31f},{rear+.21f*l,1.7f,.66f,hi-.03f,.44f},{rear+.47f*l,1.67f,.66f,hi-.16f,.37f},
        {rear+.77f*l,1.72f,.66f,hi,.47f},{fore,1.62f,.66f,.66f+.62f*(hi-.66f),.29f}};
    for(int j=0;j<4;j++)shell(hump[j],hump[j+1],{LACQUER,LACQUER,LACQUER,INK});
    lid(hump[0],LACQUER);lid(hump[4],LACQUER);
    for(int j=1;j<4;j++){
       Cut a=hump[j],b=a;
       a.z-=.07f;b.z+=.07f;
       for(Cut* q:{&a,&b}){q->w+=.03f;q->hi+=.03f;}
       shell(a,b,{INK,INK,INK,INK});
       for(int s:{-1,1})plate(s*1.75f,.86f,a.z+.07f,.13f,.27f,.21f,BRASS);
    }
 }
 void pipework(float rear,float fore){
    float r=.36f;
    int n=fine?12:8;
    for(int row=0;row<2;row++)for(int j=0;j<4-row;j++){
       float a=(j-.5f*(3-row))*.79f,b=1.06f+.66f*row,shift=.13f*(pick(20+j+row*5)-.5f);
       U mat=(j+row)%3==1?BRASS:ALLOY;
       line(pos(a,b,rear+shift),pos(a,b,fore+shift),r,mat,n);
       if(fine)for(float q:{rear+shift-.012f,fore+shift+.012f})line(pos(a,b,q-.01f),pos(a,b,q+.01f),r*.77f,INK,n);
    }
    for(float q:{.24f,.76f}){
       float c=mix(rear,fore,q);
       plate(0,2.11f,c,2.5f,.07f,.17f,INK);
       for(int s:{-1,1}){
          bar(pos(s*1.24f,2.11f,c),pos(s*1.66f,1.29f,c),.13f,INK);
          bar(pos(s*1.66f,1.31f,c),pos(s*1.72f,.67f,c),.13f,INK);
          plate(s*1.74f,.93f,c,.11f,.24f,.23f,BRASS);
       }
    }
 }
 void drums(float rear,float fore){
    int n=fine?16:7;
    for(int i=0;i<3;i++)for(int j=0;j<4;j++){
       float a=(j-1.5f)*.85f,c=mix(rear,fore,(i+.5f)/3),tall=1.17f+.21f*(pick(40+i*4+j)>.6f);
       U mat=pick(60+i*4+j)>.7f?BRASS:pick(60+i*4+j)>.36f?LACQUER:ALLOY;
       line(pos(a,.65f,c),pos(a,.65f+tall,c),.39f,mat,n);
       if(!fine)continue;
       line(pos(a,.65f+tall,c),pos(a,.67f+tall,c),.33f,INK,n);
       for(float q:{.31f,.67f})line(pos(a,.65f+q*tall,c),pos(a,.71f+q*tall,c),.412f,HULL,n);
    }
    for(int s:{-1,1})for(float y:{1.01f,1.43f})line(pos(s*1.73f,y,rear+.05f),pos(s*1.73f,y,fore-.05f),.045f,ALLOY,6);
 }
 void bed(){
    plate(0,.55f,-1.71f,3.55f,.17f,9.87f,HULL);
    float cut[]={-6.49f,-3.34f,-.17f,3.02f};
    int first=int(4*pick(5));
    for(int j=0;j<3;j++){
       float rear=cut[j]+.09f,fore=cut[j+1]-.12f;
       int load=(first+j*(pick(6)>.5f?1:3))%4;
       if(load==0||(j==2&&load==3))container(rear,fore,2.2f-.21f*(pick(7+j)>.6f));
       else if(load==1)tarpaulin(rear,fore,2.05f+.17f*pick(9+j));
       else if(load==2)pipework(rear+.05f,fore-.05f);
       else drums(rear+.09f,fore-.09f);
       for(int s:{-1,1}){
          plate(s*1.83f,.63f,.5f*(rear+fore),.13f,.15f,fore-rear,ALLOY);
          for(int k=0;k<(fine?4:2);k++)plate(s*1.86f,.83f,mix(rear,fore,(k+.5f)/(fine?4:2)),.11f,.61f,.14f,INK);
       }
    }
    plate(0,1.23f,3.13f,3.09f,1.71f,.13f,HULL);
    for(int j=-3;j<=3;j++)plate(j*.43f,1.23f,3.05f,.11f,1.61f,.09f,j%2?ALLOY:INK);
 }
 void coach(){
    constexpr int bays=10;
    float pitch=1.09f,start=-5.87f,end=start+bays*pitch;
    Coat lower{HULL,BODY,BODY,INK},upper{BODY,LACQUER,LACQUER,INK};
    Cut base[]={{-6.67f,1.68f,.21f,.92f,.1f},{-6.13f,1.93f,.12f,.92f,.08f},{5.53f,1.93f,.12f,.92f,.08f},{6.59f,1.81f,.13f,.88f,.12f},{7.14f,1.41f,.21f,.72f,.17f}};
    for(int j=0;j<4;j++)shell(base[j],base[j+1],lower);
    lid(base[0],HULL);lid(base[4],LACQUER);
    Cut glass[]={{-6.47f,1.63f,.9f,1.61f,.03f},{-6.05f,1.86f,.9f,1.61f,.03f},{5.41f,1.86f,.9f,1.61f,.03f},{6.38f,1.65f,.86f,1.58f,.05f}};
    for(int j=0;j<3;j++)shell(glass[j],glass[j+1],{INK,WINDSCREEN,WINDSCREEN,INK});
    lid(glass[0],WINDSCREEN);
    Cut screen{6.99f,1.43f,.71f,.86f,.05f};
    shell(glass[3],screen,{WINDSCREEN,WINDSCREEN,WINDSCREEN,INK});
    Cut roof[]={{-6.61f,1.61f,1.58f,1.87f,.13f},{-6.02f,1.92f,1.57f,2.03f,.23f},{5.44f,1.92f,1.57f,2.03f,.23f},{6.49f,1.62f,1.55f,1.86f,.15f}};
    for(int j=0;j<3;j++)shell(roof[j],roof[j+1],upper);
    lid(roof[0],LACQUER);lid(roof[3],INK);
    plate(0,1.71f,6.5f,1.43f,.21f,.07f,INK);
    for(int j=-2;j<=2;j++)plate(.27f*j,1.71f,6.53f,.15f,.11f,.07f,WARM);
    for(int s:{-1,1}){
       bar(pos(s*1.54f,1.57f,6.4f),pos(s*1.39f,.83f,6.98f),.1f,HULL);
       bar(pos(s*.49f,1.57f,6.42f),pos(s*.45f,.83f,7.01f),.045f,INK);
       plate(s*1.05f,.47f,7.07f,.51f,.27f,.13f,INK);
       twin(s*1.05f,.47f,7.13f,.15f,.05f);
       for(int j=0;j<=bays;j++)plate(s*1.873f,1.25f,start+j*pitch,.09f,.67f,j%5==0?.27f:.13f,j%5==0?LACQUER:HULL);
       for(int j=0;j<bays;j++){
          float q=start+(j+.5f)*pitch;
          if(j%5<4&&j!=8){
             plate(s*.89f,2.041f,q,.67f,.055f,.86f,WINDSCREEN);
             plate(s*.89f,2.028f,q,.77f,.045f,.95f,INK);
          }
          if(!fine)continue;
          if(j%2)plate(s*1.944f,.33f,q,.04f,.27f,.77f,INK);
          else for(float a:{-.22f,.22f})plate(s*1.944f,.33f,q+a,.05f,.33f,.38f,HULL);
          plate(s*1.888f,1.48f,q,.045f,.035f,pitch-.13f,INK);
       }
       for(int j=0;j<5;j++)plate(s*1.944f,.915f,-4.89f+2.17f*j,.075f,.075f,2.05f,ALLOY);
       float door=s>0?4.65f:-1.09f;
       plate(s*1.925f,.93f,door,.07f,1.47f,1.17f,INK);
       for(int j:{-1,1})plate(s*1.952f,.95f,door+.27f*j,.045f,1.35f,.45f,WINDSCREEN);
       plate(s*1.98f,1.73f,door,.13f,.09f,1.29f,LACQUER);
       plate(s*2.f,.18f,door,.21f,.07f,1.15f,ALLOY);
       if(!fine)continue;
       bar(pos(s*1.7f,1.66f,6.13f),pos(s*2.01f,1.56f,6.41f),.05f,INK);
       plate(s*2.02f,1.36f,6.44f,.15f,.41f,.1f,HULL);
       line(pos(s*1.98f,.51f,door),pos(s*1.98f,1.37f,door),.024f,BRASS,6);
       rail(s*.47f,2.2f,-.71f,1.31f,.18f,4,.024f,ALLOY);
    }
    for(float q:{-4.71f,3.31f}){
       crate(q-.83f,q+.83f,.47f,2.f,2.21f,.09f,{BODY,BODY,HULL,INK},INK);
       if(fine)for(int s:{-1,1})vent(0,2.194f,q+.4f*s,.29f);
    }
    float at=-.61f;
    for(int j=0;j<5;j++){
       float l=.29f+.13f*pick(80+j),tall=.13f+.15f*pick(90+j);
       U skin=pick(70+j)>.66f?BRASS:pick(70+j)>.33f?LACQUER:HULL;
       plate(.21f*(pick(75+j)-.5f),2.02f+.5f*tall,at+.5f*l,.76f-.2f*pick(85+j),tall,l,skin);
       at+=l+.05f;
    }
    plate(0,2.035f,-2.61f,.41f,.05f,2.31f,LACQUER);
    plate(0,1.31f,-6.55f,2.51f,.51f,.05f,INK);
    plate(0,1.31f,-6.57f,2.41f,.43f,.05f,WINDSCREEN);
    plate(0,.61f,-6.7f,2.17f,.37f,.09f,INK);
    for(int j=0;j<4;j++)plate(0,.48f+.09f*j,-6.75f,2.07f,.041f,.06f,ALLOY);
    for(int s:{-1,1}){
       plate(s*1.42f,.95f,-6.66f,.31f,.63f,.13f,HULL);
       plate(s*1.42f,1.09f,-6.735f,.21f,.29f,.05f,RED);
       plate(s*1.42f,.79f,-6.735f,.21f,.13f,.05f,WARM);
    }
 }
 void build(){
    Kind kind=haulage(m.seed);
    running(kind==Tanker);
    if(kind==Coach){coach();return;}
    cab();
    if(kind==Tanker){tail(2.13f);tank();}
    else if(kind==Flatbed){tail(1.67f);bed();}
    else {tail(2.05f);vanBody();}
 }
};
}
