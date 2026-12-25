#pragma once
#include "mesh.h"
#include "localfleet.h"

namespace cityworks {
inline bool guildSite(V p,float h,int style,int lod){
 if(h<1380||h>3550||p.z< -2040||p.z>4610||fabsf(p.x)>4850)return false;
 if(style!=2&&style!=3&&style!=4)return false;
 return !lod||((int(fabsf(p.x)*7)^int(p.z*11))&3)==1;
}
struct GuildHall {
 Mesh& m;
 V p,east,south;
 float angle,r,h;
 int style,lod;
 U wall;
 Dice site;
 GuildHall(Mesh& dst,V at,float width,float rise,int type,int detail,Dice d):
   m(dst),p(at),angle((d()-.5f)*.211f),r(fminf(width,(fabsf(p.x)-187)*.96f)),h(rise),
   style(type),lod(detail),wall(d()>.46f?TRAVERTINE:CLADDING),site(d){
   east=v(cosf(angle),0,-sinf(angle));
   south=cross(Y,east);
 }
 V point(float x,float y,float z)const{return p+(east*x+south*z)*r+Y*y;}
 void box(float x,float y,float z,float width,float height,float depth,U mat){
    m.box(point(x,y,z),v(r*width,height,r*depth),mat,angle);
 }
 void beam(float x,float y,float z,float x1,float y1,float z1,float width,U mat){
    m.beam(point(x,y,z),point(x1,y1,z1),width*r,mat);
 }
 void step(float x,float a,float z,float b,float w,float d,float corner,U mat,float taper=1){
    V low=point(x,a,z),high=point(x,b,z);
    V u=east*(r*w),v=south*(r*d),k=east*(r*corner),l=south*(r*corner);
    V rim[]={u+v-k,v-u+k,v-u-l,l-u-v,k-u-v,u-v-k,u-v+l,u+v-l};
    for(int j=0;j<8;j++){
       V s=rim[j],t=rim[(j+1)%8];
       m.quad(low+s,low+t,high+t*taper,high+s*taper,mat);
       m.tri(high,high+s*taper,high+t*taper,mat);
       m.tri(low,low+t,low+s,mat);
    }
 }
 void cornice(float x,float y,float z,float w,float d,float c,U mat){
    step(x,y-8,z,y-3,w,d,c,LOUVRE,1.055f);
    step(x,y-3,z,y+1,w*1.058f,d*1.058f,c,mat);
    if(!lod)step(x,y+1,z,y+2.42f,w*1.043f,d*1.043f,c,WEATHERED);
 }
 void cable(float x,float y,float z,float height){
    V q=point(x,y,z);
    m.drum(q,height*.22f,4.7f,3.8f,WEATHERED,12);
    m.drum(q+Y*(height*.22f),height*.62f,2.1f,1.2f,LOUVRE,10);
    m.drum(q+Y*(height*.84f),height*.16f,.97f,.58f,BRONZE,8);
    m.drum(q+Y*height,1.27f,.96f,.86f,BEACON,8);
 }
 void shaft(){
    float shoulder=h*(style==4?.704f:.665f);
    m.seed=site();
    step(0,-29,-.015f,shoulder,.888f,.782f,.229f,BAY_GLASS,.893f);
    int tiers=lod?4:11;
    for(int j=1;j<=tiers;j++){
       float u=j/float(tiers);
       float w=1-.107f*u;
       cornice(0,shoulder*u,-.015f,.902f*w,.79f*w,.217f*w,j%3?wall:BRONZE);
    }
    for(float side:{-1.f,1.f}){
       for(float face:{-1.f,1.f}){
          beam(.676f*side,-8,.572f*face,.632f*side,shoulder+3,.52f*face,.154f,wall);
          beam(.555f*side,-8,.793f*face,.498f*side,shoulder,.701f*face,.063f,WEATHERED);
          if(!lod){
            for(int j=0;j<3;j++){
               float x=side*(.097f+j*.143f);
               beam(x,-8,.784f*face,x*.89f,shoulder,.708f*face,.039f,j?wall:BRONZE);
            }
            beam(.901f*side,-8,.38f*face,.81f*side,shoulder,.34f*face,.057f,LOUVRE);
          }
       }
       V q=point(.761f*side,shoulder*.42f,-.161f);
       m.drum(q,shoulder*.473f,r*.174f,r*.139f,SMOKEGLASS,16);
       for(int j=0;j<7;j++){
         float w=(.19f-.005f*j)*r;
         m.drum(q+Y*(shoulder*(.463f*j/6)),8,w,w,j%2?BRONZE:BASALT,16);
       }
       m.drum(q+Y*(shoulder*.473f),r*.111f,r*.15f,r*.048f,wall,16);
    }
 }
 void platform(float x,float y,float radius,int number){
    float z=.721f;
    m.seed=site();
    V berth=point(x,y,z);
    float size=radius*r;
    m.drum(berth-Y*7.9f,5.6f,.68f*size,.99f*size,BASALT,8,1,PI/8-angle);
    m.drum(berth-Y*2.35f,1.92f,1.012f*size,1.056f*size,wall,8,1,PI/8-angle);
    m.drum(berth-Y*.43f,.43f,1.01f*size,1.01f*size,APRON,8,1,PI/8-angle);
    for(float s:{-1.f,1.f}){
       beam(x+s*radius*.4f,y-size*1.74f,.357f,x+s*radius*.61f,y-4,z+.088f,.047f,WEATHERED);
       beam(x+s*radius*.48f,y-size*.72f,.41f,x+s*radius*.61f,y-5,z+.091f,.035f,LOUVRE);
    }
    box(x,y-2.6f,.51f,radius*1.43f,5.18f,.42f,wall);
    if(lod)return;
    for(int j=0;j<8;j++){
       float a=(j+.5f)*PI*.25f,b=a+PI*.25f;
       auto rim=[&](float t){return berth+(east*cosf(t)+south*sinf(t))*(size*.977f);};
       V p=rim(a),q=rim(b);
       m.beam(p-Y*.63f,q-Y*.63f,.83f,WEATHERED);
       if(j==5||j==6)continue;
       m.beam(p+Y*1.31f,q+Y*1.31f,.183f,ALLOY);
       m.beam(p,p+Y*1.38f,.31f,BRONZE);
       m.box(p+Y*1.56f,v(.69f,.37f,.7f),SERVICE_LENS,angle);
       m.beam(mix(p,q,.12f)-Y*1.7f,mix(p,q,.81f)-Y*1.7f,.63f,j%2?GRATING:STRIPLIGHT);
    }
    for(int pass=0;pass<(number?2:1);pass++){
       float ang=(pass?-.47f:.41f)+.28f*site();
       V front=east*sinf(ang)+south*cosf(ang);
       float scale=size*(number?.111f:.147f);
       float spacing=(number?(pass?.388f:-.388f):0.f);
       V origin=berth+east*(spacing*size)+south*(.061f*size)+Y*(scale*.611f);
       m.seed=site();
       size_t begin=m.faces.size();
       localfleet::place(m,{origin,cross(Y,front),Y,front},scale);
       for(size_t j=begin;j<m.faces.size();j++){
          auto& f=m.faces[j];
          if(f.mat==CAB_DRIVE||f.mat==CAB_LAMP||f.mat==TAIL)f.mat=INK;
       }
       for(float s:{-1.f,1.f})for(float u:{-.96f,1.22f}){
          V foot=origin+front*(u*scale)+cross(Y,front)*(s*scale*.43f);
          m.beam(foot-Y*(scale*.616f),foot-Y*(scale*.14f),.2f*scale,BASALT);
       }
    }
 }
 void steps(){
    float a=h*.664f,run=h*.328f;
    int count=style==3?11:7;
    for(int j=0;j<count;j++){
       float t=j/float(count),w=.81f-.54f*t;
       float y=a+run*t,top=y+run/count;
       float depth=.691f-.355f*t;
       m.seed=.66f*m.seed+.34f*site();
       step(0,y,-.066f,top,w,depth,.16f,j%4==1?SMOKEGLASS:BAY_GLASS);
       cornice(0,top,-.066f,w,depth,.16f,j%3?wall:WEATHERED);
       if(lod)continue;
       for(int k:{-1,1}){
          float v=k*(w-.158f);
          beam(v,y,depth-.067f,v,top,depth-.067f,.061f,BRONZE);
       }
       for(int i=1;i<=3;i++){
          float deck=mix(y,top,i*.25f);
          box(0,deck,depth-.055f,1.99f*(w-.142f),1.7f,.039f,CLADDING);
       }
    }
    for(int side:{-1,1}){
       float x=side*.51f;
       float y=a+run*(side<0?.61f:.43f);
       step(x,a-78,.366f,y,.113f,.19f,.048f,LOUVRE);
       step(x,a,.471f,y,.089f,.12f,.025f,wall);
       beam(x,a+3,.591f,x,y,.591f,.113f,BAY_GLASS);
       cornice(x,y,.425f,.128f,.211f,.047f,BRONZE);
       box(x,y+4,.452f,.153f,8,.192f,BASALT);
    }
    if(style==2){
       platform(-.34f,a+.21f*run,.246f,1);
       platform(.31f,a+.132f*run,.261f,0);
    }
    step(0,h*.992f,-.06f,h,.234f,.261f,.083f,LOUVRE,.87f);
    cable(-.097f,h,-.072f,35+42*site());
    cable(.105f,h,.023f,19+27*site());
 }

 void fanlight(float x,float spring,float z,float w){
    constexpr int n=16;
    float depth=.032f;
    for(int j=0;j<n;j++){
       auto arch=[&](int i,float scale,float v){
         float a=PI*i/n;
         return point(x+w*cosf(a)*scale,spring+w*r*sinf(a)*scale,z+v);
       };
       V a=arch(j,1,0),b=arch(j+1,1,0),c=arch(j+1,.796f,0),d=arch(j,.796f,0);
       m.quad(a,b,c,d,wall);
       m.quad(a,arch(j,1,-depth),arch(j+1,1,-depth),b,WEATHERED);
       m.quad(c,arch(j+1,.796f,-depth),arch(j,.796f,-depth),d,BRONZE);
       m.tri(point(x,spring,z-depth),arch(j+1,.81f,-depth),arch(j,.81f,-depth),CUPOLA_GLASS);
       if(!(j%4))m.beam(point(x,spring,z-.018f),arch(j,.87f,-.016f),.022f*r,BRONZE);
    }
 }
 void halls(){
    float foot=.702f*h,reach=h-foot;
    float mid=foot+.478f*reach;
    float head=foot+.832f*reach;
    m.seed=site();
    step(0,foot,-.082f,head,.471f,.452f,.163f,BAY_GLASS);
    for(int k=0;k<6;k++){
       float y=mix(foot,head,(k+.5f)/6);
       cornice(0,y,-.082f,.468f,.451f,.159f,k==3?BRONZE:wall);
    }
    for(float side:{-1.f,1.f}){
       float x=.564f*side;
       float top=mid+side*.078f*reach;
       step(x,foot-38,.081f,top,.218f,.48f,.094f,wall,.872f);
       step(x,foot,.463f,top-5,.147f,.105f,.041f,BAY_GLASS);
       step(x,top,.076f,top+.061f*reach,.189f,.428f,.087f,LOUVRE,.914f);
       cornice(x,top+.061f*reach,.076f,.203f,.489f,.096f,BRONZE);
       for(int s:{-1,1}){
          beam(x+s*.146f,foot-4,.561f,x+s*.146f,top,.561f,.056f,BRONZE);
          beam(x+s*.109f,foot-4,.563f,x+s*.109f,top,.563f,.023f,TRAVERTINE);
       }
       if(!lod)for(int j=0;j<8;j++){
          float y=mix(foot,top,(j+.75f)/8);
          box(x,y,.556f,.322f,4,.071f,wall);
          box(x,y+3,.562f,.287f,1.52f,.09f,WEATHERED);
       }
       V vent=point(x,top+.061f*reach,-.119f);
       for(int j=0;j<3;j++){
          V a=vent+south*(.16f*r*j);
          m.drum(a,21+5*j,.063f*r,.058f*r,BASALT,12);
          m.drum(a+Y*(16+5*j),3,.07f*r,.067f*r,WEATHERED,12);
       }
       beam(side*.362f,foot,.42f,side*.362f,head,.42f,.077f,TRAVERTINE);
       beam(side*.317f,foot,.43f,side*.317f,head,.43f,.03f,BRONZE);
       beam(side*.416f,foot,-.37f,side*.416f,head,-.37f,.131f,wall);
       beam(side*.418f,foot,-.41f,side*.418f,head,-.41f,.045f,WEATHERED);
    }
    float spring=head-.37f*r;
    for(int i=-1;i<=1;i++){
       float x=i*.205f,z=.483f;
       box(x,(spring+foot)*.5f,.397f,.186f,spring-foot,.113f,CUPOLA_GLASS);
       fanlight(x,spring,z,.106f);
       for(float side:{-1.f,1.f}){
          float s=x+side*.096f;
          box(s,.5f*(spring+foot),z-.031f,.027f,spring-foot,.123f,wall);
       }
    }
    for(int j=0;j<9;j++){
       float y=mix(foot,spring,(j+.5f)/9);
       box(0,y,.461f,.62f,j%3?2.3f:7.9f,.047f,j%3?BRONZE:LOUVRE);
       if(j%3==2)box(0,y+1,.485f,.583f,1.2f,.011f,STRIPLIGHT);
    }
    platform(-.26f,foot+reach*.091f,.246f,0);
    platform(.27f,foot+reach*.156f,.257f,1);
    cornice(0,head,-.038f,.495f,.509f,.164f,wall);
    step(0,head,-.062f,head+.061f*reach,.415f,.426f,.147f,LOUVRE,.93f);
    cornice(0,head+.06f*reach,-.062f,.402f,.424f,.147f,BRONZE);
    float y=head+.06f*reach;
    float high=fminf(h-8,y+41);
    step(0,y,-.062f,high,.306f,.316f,.128f,BAY_GLASS,.86f);
    for(int j=0;j<7;j++){
       float a=mix(0.f,PI*.43f,j/7.f),b=mix(0.f,PI*.43f,(j+1.f)/7);
       m.drum(point(0,high+.251f*r*sinf(a),-.061f),r*.251f*(sinf(b)-sinf(a)),r*.327f*cosf(a),r*.327f*cosf(b),j==3?WEATHERED:CUPOLA_COPPER,28);
    }
    cable(0,high+.238f*r,-.06f,32+25*site());
 }
 void build(){
    float prior=m.seed;
    shaft();
    if(style==4)halls();
    else steps();
    m.seed=prior;
 }
};
}
