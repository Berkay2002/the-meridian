#pragma once
#include "mesh.h"
#include "spur_night.h"

namespace survey::spur {
struct Plot {
 float s,e,l,r;
 float length()const{return e-s;}
 float width()const{return fabsf(r-l);}
 Plot part(float a,float b,float c,float d)const{
   return {mix(s,e,a),mix(s,e,b),mix(l,r,c),mix(l,r,d)};
 }
 Plot inset(float edge)const{
   float side=copysignf(fminf(edge,.41f*width()),r-l),end=fminf(edge,.41f*length());
   return {s+end,e-end,l+side,r-side};
 }
};
struct Shell {
 float x,half,high,spring;
 V at(float s,float turn,float lift)const{
   float a=PI*turn;
   return point(s,x+(half+lift)*cosf(a),spring+(high+lift)*sinf(a));
 }
};

struct Viaduct {
 Mesh& m;

 void box(float s,float end,float left,float right,float lo,float hi,U paint,bool scaled=false,bool under=true){
    int spans=1+int((end-s)/731);
    auto corner=[=](float at,float across){
       return point(at,scaled?across*width(at):across,hi);
    };
    V a=corner(s,left),b=corner(s,right),drop=Y*(hi-lo);
    m.quad(a,b,b-drop,a-drop,paint);
    for(int k=1;k<=spans;k++){
       float t=mix(s,end,float(k)/spans);
       V c=corner(t,left),d=corner(t,right);
       m.quad(a,b,d,c,paint);
       m.quad(a,c,c-drop,a-drop,paint);
       m.quad(b,d,d-drop,b-drop,paint);
       if(under&&lo>-630)m.quad(a-drop,b-drop,d-drop,c-drop,paint);
       a=c;b=d;
    }
    m.quad(a,b,b-drop,a-drop,paint);
 }
 void block(Plot p,float lo,float hi,U paint){
    box(p.s,p.e,p.l,p.r,lo,hi,paint,false,false);
 }
 U cladding(Dice& d){
    float f=d();
    return f<.61f?SPUR_ROOF:f<.83f?SPUR_BRONZE:SPUR_RECESS;
 }

 void skylights(Plot p,float base,float room,Dice& d){
    bool lengthwise=p.length()>p.width();
    int rows=1+d.choose(3);
    float kerb=base+fminf(room,11+8*d()),glass=base+fminf(room,21+19*d());
    block(p,base,kerb,SPUR_RECESS);
    for(int k=0;k<rows;k++){
       float a=(k+.16f)/rows,b=(k+.84f)/rows;
       if(rows>1&&d()<.14f)continue;
       m.seed=d();
       block(lengthwise?p.part(.05f,.95f,a,b):p.part(a,b,.05f,.95f),kerb,glass,SPUR_GLASS);
    }
 }
 void ducts(Plot p,float base,float room,float tone,Dice& d){
    bool lengthwise=p.length()>p.width();
    int runs=2+d.choose(3);
    for(int k=0;k<runs;k++){
       float a=(k+.2f+.13f*d())/runs,b=a+(.27f+.26f*d())/runs;
       float from=.21f*d(),to=1-.23f*d();
       m.seed=sat(tone+.37f*(d()-.5f));
       block(lengthwise?p.part(from,to,a,b):p.part(a,b,from,to),base,base+fminf(room,13+31*d()),cladding(d));
    }
 }
 void fans(Plot p,float base,float room,Dice& d){
    float top=base+fminf(room,19+22*d());
    int rows=1+int(p.length()/118),columns=1+int(p.width()/118);
    m.seed=.13f+.4f*d();
    block(p,base,top-8,SPUR_BRONZE);
    float r=.36f*fminf(p.length()/rows,p.width()/columns);
    for(int i=0;i<rows;i++)for(int j=0;j<columns;j++){
       if(d()<.17f)continue;
       V foot=point(mix(p.s,p.e,(i+.5f)/rows),mix(p.l,p.r,(j+.5f)/columns),top-9);
       m.drum(foot,9,r,r*.94f,SPUR_RECESS,8);
    }
 }
 void house(Plot p,float base,float room,float tone,Dice& d){
    float rise=fminf(room,17+93*d()*d());
    m.seed=sat(tone+.29f*(d()-.5f));
    U skin=cladding(d);
    block(p,base,base+rise,skin);
    float left=room-rise;
    if(left<9||d()<.34f)return;
    float a=.08f+.34f*d(),c=.09f+.31f*d();
    m.seed=sat(m.seed-.13f+.26f*d());
    block(p.part(a,a+.23f+.3f*d(),c,c+.26f+.33f*d()),base+rise,base+rise+fminf(left,12+47*d()),
          skin==SPUR_RECESS?SPUR_ROOF:SPUR_RECESS);
 }
 void well(Plot p,float base,float room,float tone,Dice& d){
    float top=base+fminf(room,16+24*d());
    float rim=.07f+.05f*d();
    m.seed=sat(tone+.19f);
    block(p.part(0,1,0,rim),base,top,SPUR_ROOF);
    block(p.part(0,1,1-rim,1),base,top,SPUR_ROOF);
    block(p.part(0,rim,rim,1-rim),base,top,SPUR_ROOF);
    block(p.part(1-rim,1,rim,1-rim),base,top,SPUR_ROOF);
    block(p.part(rim,1-rim,rim,1-rim),base,base+3,SPUR_RECESS);
 }
 void roofscape(Plot p,float base,float ceiling,float clutter,float tone,Dice& d){
    float along=p.length(),across=p.width(),longest=fmaxf(along,across);
    if(longest>390||(longest>205&&d()<.53f)){
       if(longest<920&&d()<.13f)return;
       float cut=.28f+.44f*d(),gap=(5+15*d())/longest;
       bool lengthwise=along>across*(.78f+.45f*d());
       roofscape(lengthwise?p.part(0,cut-gap,0,1):p.part(0,1,0,cut-gap),base,ceiling,clutter,tone,d);
       roofscape(lengthwise?p.part(cut+gap,1,0,1):p.part(0,1,cut+gap,1),base,ceiling,clutter,tone,d);
       return;
    }
    float room=ceiling-base,use=d()/clutter;
    if(use>=1||room<7||fminf(along,across)<27)return;
    Plot q=p.inset(5+19*d());
    if(use<.41f)house(q,base,room,tone,d);
    else if(use<.62f)skylights(q,base,room,d);
    else if(use<.8f)ducts(q,base,room,tone,d);
    else if(use<.91f)fans(q,base,room,d);
    else well(q,base,room,tone,d);
 }
 void slabs(Plot p,float lo,float hi,float ceiling,float clutter,float tone,Dice& d){
    float along=p.length(),across=p.width(),longest=fmaxf(along,across);
    if(longest>1410||(longest>610&&d()<.63f)){
       float cut=.23f+.54f*d(),shift=.27f*(d()-.5f);
       bool lengthwise=along>across*(.7f+.5f*d());
       slabs(lengthwise?p.part(0,cut,0,1):p.part(0,1,0,cut),lo,hi,ceiling,clutter,sat(tone+shift),d);
       slabs(lengthwise?p.part(cut,1,0,1):p.part(0,1,cut,1),lo,hi,ceiling,clutter,sat(tone-shift),d);
       return;
    }
    Plot q=p.inset(4+11*d());
    float top=hi-fminf(.34f*(hi-lo),29*d());
    m.seed=sat(tone+.16f*(d()-.5f));
    block(q,lo,top,d()<.74f?SPUR_ROOF:SPUR_BRONZE);
    roofscape(q.inset(13),top,ceiling,clutter*(.34f+.71f*d()),tone,d);
 }

 void ribbon(float left,float right,float lo,float hi,U paint,float fill,float pace,float dark,float pale,Dice& d){
    float end=9150;
    for(float s=-length();s<end;){
       float e=fminf(end,s+pace*(.31f+1.38f*d()));
       if(end-e<80)e=end;
       m.seed=mix(dark,pale,d());
       if(d()<fill)box(s,e-7-13*d(),left,right,lo,hi,paint,true,false);
       s=e;
    }
 }
 void trackside(float f,Dice& d){
    for(float s=-length()+90;s<8000;){
       float span=130+1370*d()*d();
       float w=width(s+.5f*span);
       float inner=w*(d()<.27f?.713f:.784f+.071f*d()),outer=w*(.893f+.06f*d());
       float roof=47+88*d();
       slabs({s,s+span,inner*f,outer*f},-12,roof,197,.63f,.16f+.51f*d(),d);
       if(d()<.13f)box(s+.31f*span,s+.31f*span+37+58*d(),.79f*f,.81f*f,roof,roof+31,SPUR_BEACON,true,false);
       s+=span+(d()<.23f?380+960*d():23+129*d());
    }
 }
 void causeway(){
   float a=-length(),b=9150;
   m.seed=.48f;
   box(a,b,-1,1,-208,0,SPUR_RECESS,true);
   Dice d{29187};
   ribbon(-.079f,.079f,-19,54,SPUR_BRONZE,1,870,.09f,.45f,d);
   ribbon(-.029f,.029f,51,79,SPUR_RECESS,.83f,1210,.3f,.6f,d);
   for(int sign:{-1,1}){
     float f=float(sign);
     ribbon(.296f*f,.525f*f,-5,18,SPUR_ROOF,1,1910,.61f,.89f,d);
     ribbon(.361f*f,.427f*f,15,38,SPUR_RECESS,1,1340,.08f,.71f,d);
     ribbon(.487f*f,.529f*f,14,57,SPUR_GLASS,.46f,1270,.2f,.71f,d);
     ribbon(.557f*f,.651f*f,-5,14,SPUR_BRONZE,.54f,870,.02f,.36f,d);
     ribbon(.704f*f,.774f*f,-47,62,SPUR_BRONZE,.94f,1460,.21f,.54f,d);
     ribbon(.737f*f,.761f*f,56,83,SPUR_LAMP,.62f,740,.1f,.9f,d);
     ribbon(.958f*f,1.035f*f,-329,109,SPUR_ROOF,1,1630,.74f,1,d);
     ribbon(.939f*f,.971f*f,-38,119,SPUR_BRONZE,.59f,470,.2f,.8f,d);
     trackside(f,d);
   }
   for(float s=a+300;s<b-300;){
      m.seed=.17f+.52f*d();
      float reach=d()<.41f?.69f:.53f,skew=d()<.5f?-1.f:1.f;
      box(s,s+17+39*d(),d()<.37f?.08f*skew:-reach*skew,reach*skew,3,24,cladding(d),true,false);
      s+=210+1260*d()*d();
   }
   for(int j=0;j<24;j++){
      float s=mix(a+2700,b-900,j/24.f);
      float r=width(s);
      m.seed=.32f+.4f*rnd(j+84251);
      for(int sign:{-1,1}){
        float f=sign*r;
        float reach=s<a+9120?.84f:.67f;
        V foot=point(s,f*reach,-deck(s)-169);
        V head=point(s,f*reach,-382);
        m.tube(foot,head,r*.174f,r*.122f,SPUR_RECESS,8);
        m.tube(head-Y*85,head+Y*242,r*.13f,r*.279f,SPUR_BRONZE,8);
        if(s>a+11270)m.beam(head,point(s,r*sign*.97f,-166),r*.13f,SPUR_RECESS);
      }
      if(s>a+14900)box(s-132,s+132,-r,r,-398,-182,SPUR_RECESS);
   }
 }

 void plate(const Shell& c,float s,float e,float u,float w,float lo,float hi,U paint){
    V a=c.at(s,u,hi),b=c.at(s,w,hi),p=c.at(e,w,hi),q=c.at(e,u,hi);
    V a0=c.at(s,u,lo),b0=c.at(s,w,lo),p0=c.at(e,w,lo),q0=c.at(e,u,lo);
    m.quad(a,b,p,q,paint);
    m.quad(a,b,b0,a0,paint);m.quad(q,p,p0,q0,paint);
    m.quad(a,q,q0,a0,paint);m.quad(b,p,p0,b0,paint);
 }
 static constexpr int strips=9;
 static float seam(int k){
    constexpr float edge[strips+1]={0,.054f,.101f,.157f,.204f,.261f,.319f,.368f,.429f,.5f};
    return k<=strips?edge[k]:1-edge[2*strips-k];
 }
 static bool haunch(int k){return k<4||k>=2*strips-4;}
 void rib(const Shell& c,float s,float e,float proud,U paint){
    float step=c.half/1670;
    for(int k=0;k<2*strips;k++){
       float skin=haunch(k)?0:-61*step;
       plate(c,s,e,seam(k),seam(k+1),skin-51*step,skin+proud*step,paint);
    }
 }
 void monitor(const Shell& c,float start,float end,Dice& d){
    float step=c.half/1670;
    for(float s=start;s<end-90;){
       float run=fminf(end-s,190+610*d()),half=.021f+.017f*d(),lean=.011f*(d()-.5f);
       float top=(-19+43*d())*step;
       m.seed=.14f+.57f*d();
       plate(c,s,s+run,.5f+lean-half,.5f+lean+half,-70*step,top,d()<.6f?SPUR_ROOF:SPUR_BRONZE);
       for(float t=s+18;t<s+run-61;){
          float bit=37+83*d(),slot=half*(.31f+.34f*d());
          m.seed=d();
          plate(c,t,t+bit,.5f+lean-slot,.5f+lean+slot,top,fminf(43*step,top+(9+19*d())*step),d()<.48f?SPUR_GLASS:SPUR_RECESS);
          t+=bit+17+111*d();
       }
       s+=run+(d()<.31f?140+290*d():22+37*d());
    }
 }
 void vault(const Shell& c,float start,float end,Dice& d){
    float step=c.half/1670;
    for(float s=start;s<end;){
       float span=fminf(end-s,590+1690*d());
       if(end-s-span<610)span=end-s;
       float glazing=d()<.21f?.09f+.17f*d():.83f+.14f*d(),tone=.25f+.41f*d();
       U cover[2*strips];float patina[2*strips];
       auto renew=[&](int k){
          bool spine=k>=strips-2&&k<strips+2;
          float share=k==3||k==2*strips-4?.67f*glazing:haunch(k)?.11f*glazing:spine?.21f*glazing:glazing;
          cover[k]=d()<share?SPUR_GLASS:d()<.83f?SPUR_ROOF:SPUR_BRONZE;
          patina[k]=cover[k]==SPUR_GLASS?.27f+.49f*d():sat(tone+.24f*(d()-.5f));
       };
       for(int k=0;k<2*strips;k++)renew(k);
       m.seed=sat(tone+.21f);
       rib(c,s-19,s+27+21*d(),41,SPUR_ROOF);
       monitor(c,s+73+60*d(),s+span-66,d);
       for(float t=s+51;t<s+span-19;){
          float bay=t+330>s+span?s+span-t-24:114+171*d();
          for(int k=0;k<2*strips;k++){
             if(d()<.09f)renew(k);
             bool open=!haunch(k)&&glazing>.5f&&d()<.021f;
             if(open)continue;
             float skin=(haunch(k)?0:-61)*step,ease=d()<.09f?9*step:0;
             m.seed=d()<.037f?d():sat(patina[k]+.08f*(d()-.5f));
             plate(c,t,t+bay-3,seam(k)+.0009f,seam(k+1)-.0009f,skin-(haunch(k)?69:17)*step,skin+ease,cover[k]);
             if(cover[k]==SPUR_GLASS||d()>.21f)continue;
             float u=mix(seam(k),seam(k+1),.17f+.31f*d()),w=mix(u,seam(k+1),.38f+.41f*d());
             float from=t+bay*(.11f+.24f*d());
             m.seed=d();
             plate(c,from,from+bay*(.26f+.31f*d()),u,w,skin,skin+(14+31*d()*d())*step,d()<.37f?SPUR_GLASS:SPUR_RECESS);
          }
          m.seed=sat(tone+.2f*(d()-.4f));
          bool stout=d()<.19f;
          rib(c,t+bay-3,t+bay+(stout?29.f:12.f),stout?27.f:11.f,stout?SPUR_ROOF:SPUR_BRONZE);
          t+=bay+(stout?29.f:12.f);
       }
       for(int k:{3,7,2*strips-7,2*strips-3})for(float t=s+80*d();t<s+span-120;){
          float run=fminf(s+span-t,260+920*d());
          float skin=(haunch(k-1)||haunch(k)?0:-61)*step;
          m.seed=.3f+.4f*d();
          if(d()<.67f)plate(c,t,t+run,seam(k)-.0033f,seam(k)+.0033f,skin-10*step,skin+21*step,SPUR_ROOF);
          t+=run+30;
       }
       s+=span;
    }
    m.seed=.58f;
    rib(c,end-21,end+34,43,SPUR_ROOF);
    for(float f:{-1.f,1.f}){
      float across=c.x+f*c.half,edge=.081f*c.half;
      box(start-83,end+52,across-edge,across+edge,0,c.spring+11,SPUR_RECESS);
      slabs({start-180,end+90,across-1.35f*edge,across+1.35f*edge},c.spring-65,c.spring+21,c.spring+45,.71f,.37f,d);
    }
 }

 void coolingTowers(float s,float x,Dice& d){
    m.seed=.29f;
    block({s-590,s+610,x-560,x+590},-1700,116,SPUR_RECESS);
    slabs({s-580,s+600,x-550,x+580},90,168,310,.57f,.38f,d);
    constexpr float site[][3]={{-411,-318,151},{-372,71,176},{-61,-297,133},{12,214,189},{281,-226,164},{434,163,122},{391,449,97}};
    for(auto& at:site){
       V foot=point(s+at[0],x+at[1],131);
       float r=at[2],h=r*(3.4f+.9f*d()),waist=.64f+.07f*d();
       m.seed=.31f+.37f*d();
       m.drum(foot,.66f*h,r,r*waist,SPUR_ROOF,20);
       m.drum(foot+Y*(.66f*h),.34f*h,r*waist,r*(waist+.09f),SPUR_ROOF,20);
       m.drum(foot+Y*h,3,r*(waist+.03f),r*(waist+.03f),SPUR_RECESS,20);
    }
 }
 void lighter(V centre,V ahead,float size,U skin){
    V side=unit(cross(Y,ahead));
    m.tube(centre-ahead*size,centre+ahead*(.37f*size),.23f*size,.21f*size,skin,6);
    m.tube(centre+ahead*(.37f*size),centre+ahead*size,.21f*size,.07f*size,SPUR_ROOF,6);
    for(float f:{-1.f,1.f})
       m.beam(centre+side*(f*.31f*size)-ahead*(.91f*size),centre+side*(f*.34f*size)+ahead*(.12f*size),.17f*size,SPUR_BRONZE);
    m.beam(centre+Y*(.19f*size)-ahead*(.6f*size),centre+Y*(.17f*size)+ahead*(.29f*size),.13f*size,SPUR_RECESS);
 }
 V heading(float s,float x,float angle){
    V along=unit(point(s+50,x,0)-point(s-50,x,0)),side=unit(cross(Y,along));
    return along*cosf(angle)+side*sinf(angle);
 }
 void landingTerrace(float s,float x,float f,Dice& d){
    constexpr float level[]={612,734,498};
    constexpr float site[][4]={{-600,-140,-530,410},{-90,330,-340,610},{370,610,-510,170}};
    m.seed=.21f;
    block({s-420,s+490,x-f*510,x+f*120},-1700,430,SPUR_RECESS);
    for(int j=0;j<3;j++){
       Plot deck{s+site[j][0],s+site[j][1],x+f*site[j][2],x+f*site[j][3]};
       float h=level[j];
       for(float a:{.13f,.87f})for(float b:{.16f,.84f})
          m.tube(point(mix(deck.s,deck.e,a),mix(deck.l,deck.r,b),-1690),point(mix(deck.s,deck.e,a),mix(deck.l,deck.r,b),h-20),47,33,SPUR_RECESS,7);
       m.seed=.18f+.24f*d();
       block(deck,h-41,h,SPUR_BRONZE);
       for(int k=0;k<4;k++){
          m.seed=.16f+.33f*d();
          block(deck.part(.02f,.98f,.012f+.247f*k,.24f+.247f*k),h,h+5,SPUR_ROOF);
       }
       slabs(deck.part(.03f,.97f,.01f,.21f),h,h+61+40*d(),h+190,.74f,.47f,d);
       block(deck.part(.02f,.06f,.31f,.97f),h+5,h+24,SPUR_LAMP);
       for(int k=0;k<2;k++){
          float a=mix(deck.s,deck.e,.31f+.41f*k),b=mix(deck.l,deck.r,.41f+.34f*d());
          m.seed=.4f+.5f*d();
          if(j!=2||k)lighter(point(a,b,h+37),heading(a,b,2.4f*d()-1.2f),71+53*d(),d()<.6f?SPUR_ROOF:SPUR_BRONZE);
       }
    }
 }
 void condensers(float s,float x,float f,Dice& d){
    m.seed=.33f;
    block({s-610,s+630,x-f*540,x+f*430},-1700,209,SPUR_RECESS);
    slabs({s-600,s+620,x-f*530,x+f*420},180,263,360,.62f,.33f,d);
    for(int bank=0;bank<3;bank++){
       float from=s-560+405*bank,deep=bank==1?610.f:430.f;
       float h=590+139*bank-211*(bank==2);
       Plot frame{from,from+331,x-f*490,x+f*(deep-220)};
       for(float a:{.08f,.92f})for(int k=0;k<4;k++)
          m.tube(point(mix(frame.s,frame.e,a),mix(frame.l,frame.r,.06f+.29f*k),200),
                 point(mix(frame.s,frame.e,a),mix(frame.l,frame.r,.06f+.29f*k),h-30),17,17,SPUR_RECESS,5);
       m.seed=.21f+.27f*d();
       block(frame,h-38,h,SPUR_BRONZE);
       int rows=int(frame.width()/109);
       for(int i=0;i<3;i++)for(int j=0;j<rows;j++){
          if(d()<.07f)continue;
          m.seed=.2f+.5f*d();
          m.drum(point(mix(frame.s,frame.e,(i+.5f)/3),mix(frame.l,frame.r,(j+.5f)/rows),h),13,46,43,SPUR_RECESS,9);
       }
       m.seed=.62f;
       for(int i=1;i<3;i++)block(frame.part(i/3.f-.025f,i/3.f+.025f,0,1),h,h+21,SPUR_ROOF);
    }
 }
 void crescentBerth(float s,float x,float f,Dice& d){
    m.seed=.24f;
    block({s-570,s+580,x-f*560,x-f*210},-1700,340,SPUR_RECESS);
    slabs({s-560,s+570,x-f*550,x-f*220},310,420,590,.7f,.44f,d);
    constexpr int steps=13;
    auto rim=[&](int k,float r,float h){
       float a=(-.71f+1.42f*k/steps)*PI;
       return point(s+r*sinf(a),x-f*.81f*r*cosf(a),h);
    };
    for(int k=0;k<steps;k++){
       if(k==9)continue;
       float hi=k<4?690.f:k<8?770.f:611.f,inner=371+21*(k%3==1);
       m.seed=.19f+.38f*d();
       V a=rim(k,inner,hi),b=rim(k+1,inner,hi),c=rim(k+1,614,hi),e=rim(k,614,hi),drop=Y*270;
       U skin=d()<.7f?SPUR_ROOF:SPUR_BRONZE;
       m.quad(a,b,c,e,skin);
       m.quad(a,b,b-drop,a-drop,skin);m.quad(e,c,c-drop,e-drop,skin);
       m.quad(a,e,e-drop,a-drop,skin);m.quad(b,c,c-drop,b-drop,skin);
       V heart=(a+b+c+e)*.25f;
       m.tube(heart-Y*2100,heart-Y*200,53,41,SPUR_RECESS,6);
       if(d()<.72f){
          m.seed=.2f+.6f*d();
          m.beam(mix(a,e,.24f)+Y*23,mix(b,c,.31f)+Y*(23+19*d()),39+31*d(),cladding(d));
       }
       if(d()<.5f)m.beam(mix(a,e,.79f)+Y*14,mix(a,e,.79f)+(b-a)*.31f+Y*14,29,SPUR_LAMP);
    }
    m.seed=.71f;
    lighter(point(s+30,x+f*20,590),heading(s,x,1.31f),291,SPUR_ROOF);
 }
 void ventStacks(float s,float x,float f,Dice& d){
    m.seed=.37f;
    block({s-560,s+600,x-f*540,x+f*570},-1700,151,SPUR_RECESS);
    slabs({s-550,s+590,x-f*530,x+f*560},120,226,470,.76f,.35f,d);
    constexpr float site[][4]={{-293,-181,109,1194},{-44,-231,91,1041},{171,-94,97,1137},{-181,204,74,760},{262,266,126,642}};
    for(auto& at:site){
       V foot=point(s+at[0],x+f*at[1],180),head=point(s+at[0],x+f*at[1],at[3]);
       m.seed=.27f+.46f*d();
       m.tube(foot,mix(foot,head,.29f),at[2]*1.33f,at[2],SPUR_RECESS,14);
       m.tube(mix(foot,head,.29f),head,at[2],at[2]*.68f,SPUR_ROOF,14);
       for(float a:{.51f,.77f})
          m.tube(mix(foot,head,a),mix(foot,head,a)+Y*21,at[2]*1.16f,at[2]*1.16f,SPUR_BRONZE,14);
       m.tube(head,head+Y*4,at[2]*.53f,at[2]*.53f,SPUR_RECESS,14);
    }
    for(int k=0;k<3;k++){
       m.seed=.3f+.3f*d();
       m.beam(point(s+site[k][0],x+f*site[k][1],610+73*k),point(s+site[k+1][0],x+f*site[k+1][1],590+41*k),39,SPUR_BRONZE);
    }
 }
 void freightTurret(float s,float x,float f,Dice& d){
    m.seed=.27f;
    block({s-470,s+610,x-f*540,x+f*390},-1700,317,SPUR_RECESS);
    slabs({s-460,s+600,x-f*530,x+f*380},290,381,520,.77f,.41f,d);
    m.seed=.46f;
    block({s-90,s+290,x-f*260,x+f*110},370,861,SPUR_BRONZE);
    slabs({s-101,s+301,x-f*271,x+f*121},840,893,1010,.8f,.53f,d);
    for(int k=0;k<3;k++){
       float from=x+f*(k==1?230.f:-420.f),h=640+91*k;
       float at=s-310+k*351;
       m.seed=.33f+.31f*d();
       V a=point(at,from,h),b=point(at+57*(k-1),x+f*(540+80*k),h+24);
       m.beam(a,b,61,SPUR_ROOF);
       m.tube(point(at,mix(from,x+f*(540+80*k),.61f),-1690),mix(a,b,.61f),61,34,SPUR_RECESS,7);
       m.beam(mix(a,b,.84f),mix(a,b,.84f)-Y*390,31,SPUR_RECESS);
       m.beam(mix(a,b,.84f)-Y*300,mix(a,b,.84f)-Y*410,107,k==1?SPUR_BRONZE:SPUR_ROOF);
    }
 }
 void hub(int k,float f,Dice& d){
    float s=spur::hub(k),x=f*hubAcross;
    if(k==0&&f>0)condensers(s,x,f,d);
    else if(k==0)ventStacks(s,x,f,d);
    else if(k==1&&f>0)landingTerrace(s,x,f,d);
    else if(k==1)coolingTowers(s,x,d);
    else if(f>0)freightTurret(s,x,f,d);
    else crescentBerth(s,x,f,d);
 }

 void buttresses(Plot p,float lo,float hi,Dice& d){
    float out=copysignf(1,p.r-p.l);
    for(float s=p.s+15;s<p.e-40;){
       float run=21+49*d(),top=mix(lo,hi,.71f+.27f*d());
       m.seed=.13f+.5f*d();
       block({s,s+run,p.r-3*out,p.r+out*(17+31*d())},lo,top,d()<.6f?SPUR_ROOF:SPUR_RECESS);
       s+=run+61+190*d();
    }
    for(int k=0;k<2+d.choose(3);k++){
       float h=mix(lo,hi,.36f+.55f*d()),end=p.s-19-16*d();
       m.seed=.2f+.45f*d();
       block({end,p.s+3,mix(p.l,p.r,.51f+.2f*d()),p.r},h,h+27+43*d(),SPUR_BRONZE);
       block({p.s+.12f*p.length(),p.e-.09f*p.length(),p.r-3*out,p.r+out*(13+23*d())},h-91,h-60,SPUR_BRONZE);
    }
 }
 void wings(float f,Dice& d){
    for(float s=-8950;s<7180;){
       float span=fminf(7380-s,370+1090*d());
       float reach=4530+1370*d()*(.35f+.65f*d()),rise=170+470*d()*d()+90*d();
       for(int k=0;k<3;k++)
          if(s<spur::hub(k)+hubReach&&s+span>spur::hub(k)-hubReach)reach=fminf(reach,4570+30*d());
       float tone=.17f+.5f*d();
       m.seed=.11f+.79f*d();
       block({s,s+span,4160*f,reach*f},-1780,rise-70,SPUR_RECESS);
       slabs({s+9,s+span-9,4090*f,(reach-8)*f},rise-110,rise,fminf(875,rise+31+170*d()),.69f,tone,d);
       buttresses({s,s+span,4160*f,reach*f},-1700,rise-90,d);
       if(reach>4910&&span>510){
          float low=rise*(.31f+.34f*d()),out=fminf(5940,reach+190+410*d());
          Plot annex{s+.12f*span,s+(.47f+.4f*d())*span,(reach-20)*f,out*f};
          m.seed=.2f+.4f*d();
          block(annex,-1780,low-40,SPUR_RECESS);
          slabs(annex.inset(9),low-60,low,low+110,.7f,sat(tone+.12f),d);
       }
       s+=span+(d()<.21f?230+390*d():14+61*d());
    }
 }
 void sheds(){
    Dice d{124070};
    m.seed=.37f;
    box(-8970,10900,-4320,4210,-1710,-88,SPUR_RECESS);
    box(8580,11200,-2610,2570,-138,231,SPUR_RECESS);
    slabs({8600,11180,-2590,-470},205,337,640,.79f,.42f,d);
    slabs({8600,11180,510,2550},205,352,670,.79f,.36f,d);
    slabs({8600,9270,-460,500},205,391,590,.75f,.45f,d);
    slabs({10540,11180,-460,500},205,301,520,.75f,.31f,d);
    for(float s=9290;s<10500;){
       float run=fminf(10520-s,150+230*d());
       m.seed=d();
       block({s,s+run-21,-431+40*d(),471-50*d()},229,252+31*d(),SPUR_GLASS);
       s+=run;
    }
    vault({0,1670,1260,420},-7380,6470,d);
    vault({0,1510,625,372},-10001,-8300,d);
    for(int side:{-1,1}){
      float f=float(side);
      float shift=side>0?0:1880;
      float farEnd=side>0?5910:3430,first=-6990+shift;
      m.seed=.31f;
      box(-9410,9690,f*1820,f*3690,-239,63,SPUR_RECESS);
      slabs({-9390,first-60,f*1830,f*3680},40,101,160,.68f,.35f,d);
      slabs({farEnd+60,9670,f*1830,f*3680},40,101,160,.74f,.4f,d);
      slabs({first,farEnd,f*1830,f*2130},40,93,160,.8f,.27f,d);
      vault({f*2870,678,412,382},first,farEnd,d);
      m.seed=.28f;
      box(-7900+shift,farEnd+410,f*3640,f*4220,-1640,401,SPUR_RECESS);
      slabs({-7890+shift,farEnd+400,f*3650,f*4210},380,458,532,.83f,.39f,d);
      m.seed=.3f;
      box(-8460,6470,f*4230,f*4440,-1350,51,SPUR_RECESS);
      wings(f,d);
      for(int k=0;k<3;k++)hub(k,f,d);
      for(int j=0;j<5;j++){
         float progress=800*j;
         float head=7510+progress-70*d(),deep=610+100*d();
         float y=320+j*139,inner=2380+progress*.27f,outer=5380-progress*.34f;
         float split=mix(inner,outer,.34f+.31f*d()),low=y-41-120*d();
         m.seed=.2f+.3f*d();
         bool tall=d()<.5f;
         block({head,head+deep,f*inner,f*split},-1760,(tall?y:low)-60,SPUR_RECESS);
         block({head+30*d(),head+deep-60*d(),f*split,f*outer},-1760,(tall?low:y)-60,SPUR_RECESS);
         float tone=.24f+.41f*d();
         slabs({head+9,head+deep-9,f*(inner+11),f*(split-13)},(tall?y:low)-90,tall?y:low,y+89,.77f,tone,d);
         slabs({head+40,head+deep-69,f*(split+13),f*(outer-11)},(tall?low:y)-90,tall?low:y,y+89,.77f,sat(tone+.1f),d);
      }
    }
    m.seed=.3f;
    box(6220,7580,-4480,4480,290,551,SPUR_RECESS);
    slabs({6232,6830,-4470,4470},530,594,687,.72f,.42f,d);
    slabs({7180,7568,-4470,4470},530,583,687,.72f,.36f,d);
    for(float x=-4390;x<4300;){
       float run=fminf(4390-x,170+590*d());
       m.seed=d();
       block({6850+40*d(),7160-50*d(),x,x+run-19},549,611+66*d(),d()<.54f?SPUR_GLASS:SPUR_ROOF);
       x+=run+(d()<.2f?110*d():0);
    }
    for(int j=0;j<13;j++){
       float x=(j-6)*506.f+90*(d()-.5f),half=121+70*d();
       float from=7600+130*d(),to=8590+90*d();
       m.seed=.2f+.4f*d();
       block({from,to,x-half,x+half},0,232+90*d(),SPUR_RECESS);
       slabs({from+10,to-10,x-half+6,x+half-6},221,331,392,.63f,.3f+.2f*d(),d);
       if(d()<.47f)block({to-260*d()-90,to,x+half+11,x+half+39},0,300,SPUR_LAMP);
    }
 }

 void gantry(float s,float left,float right,float lo,float hi,Dice& d){
    float span=right-left;
    m.seed=.26f+.3f*d();
    for(float x:{left,right}){
       block({s-131,s+131,x-170,x+170},-505,lo-90,SPUR_RECESS);
       slabs({s-151,s+151,x-191,x+191},lo-110,hi-30,hi+60,.8f,.37f,d);
    }
    for(float at:{-103.f,103.f}){
       m.seed=.29f+.33f*d();
       block({s+at-23,s+at+23,left,right},lo,hi,SPUR_ROOF);
    }
    for(float x=left+90;x<right-90;){
       m.seed=.2f+.5f*d();
       block({s-83,s+83,x,x+21+19*d()},lo+20,hi-14,d()<.6f?SPUR_BRONZE:SPUR_ROOF);
       if(d()<.24f)block({s+111,s+137,x,x+57},lo+31,hi+19,SPUR_LAMP);
       x+=130+151*d()+.017f*span;
    }
    float cab=mix(left,right,.23f+.5f*d());
    m.seed=.51f;
    block({s-161,s+163,cab-93,cab+93},lo-31,hi+47,SPUR_BRONZE);
 }
 void sidings(){
    Dice d{73323};
    for(int k=0;k<2;k++){
      float sign=k?-1.f:1.f;
      float start=k?-31520.f:-34090.f;
      m.seed=.4f;
      box(start,start+6940,1610*sign,3120*sign,-1750,-93,SPUR_RECESS);
      for(float s=start+20;s<start+6500;){
         float span=fminf(start+6920-s,310+1340*d());
         float outer=3080-610*d()*d(),roof=90+170*d();
         slabs({s,s+span,(1640+150*d())*sign,outer*sign},-120,roof,fminf(480,roof+40+170*d()),.72f,.18f+.49f*d(),d);
         s+=span+31+180*d()*d();
      }
    }
    gantry(-26900,-2210,2240,783,887,d);
    gantry(-29200,-2170,1310,671,761,d);
    gantry(-30310,-730,2290,540,611,d);
    gantry(-25340,-2060,610,602,667,d);
 }

 void build(){
   causeway();
   sidings();
   sheds();
 }
};

inline void carriages(Mesh& m,float time){
 for(int i=0;i<4;i++){
    float sign=i<2?1.f:-1.f;
    float route=i==0?-47100+181*time:i==1?-32500+197*time:i==2?-6100-137*time:-22500-208*time;
    for(int j=0;j<9;j++){
       float s=route-j*sign*244;
       auto node=[=](float at,float h){
         return point(at,width(at)*sign*.394f,h);
       };
       V a=node(s-115,123),b=node(s+115,123);
       m.seed=.31f+.46f*rnd(8813+i*293+j);
       m.beam(a,b,155,j%3?SPUR_ROOF:SPUR_BRONZE);
       m.beam(a+Y*77,b+Y*77,74,SPUR_GLASS);
       if(j==0)m.beam(node(s+sign*64,170),node(s+sign*116,170),136,SPUR_BEACON);
    }
 }
}
constexpr int tenderCount=9;
inline V tenderPosition(int i,float time){
 Dice d{hash32(60217+97*i)};
 float along=-9200+15800*d(),across=6900*(d()-.5f),height=2050+870*d();
 float reach=1500+3100*d(),swing=900+1900*d(),turn=d()<.5f?-1.f:1.f;
 float phase=2*PI*d()+turn*time*(127+71*d())/fmaxf(reach,swing);
 return point(along+reach*sinf(phase),across+swing*cosf(phase),height);
}
inline void tenders(Mesh& m,float time){
 for(int i=0;i<tenderCount;i++){
    V centre=tenderPosition(i,time);
    V ahead=unit(tenderPosition(i,time+.25f)-tenderPosition(i,time-.25f));
    m.seed=.41f+.5f*rnd(4177+i);
    float size=61+57*rnd(1451+i);
    Viaduct{m}.lighter(centre,ahead,size,i%3?SPUR_ROOF:SPUR_BRONZE);
    m.beam(centre-ahead*(1.07f*size),centre-ahead*(.98f*size),.19f*size,SPUR_BEACON);
 }
}
inline void trains(Mesh& m,float time){
 carriages(m,time);
 tenders(m,time);
}
}
