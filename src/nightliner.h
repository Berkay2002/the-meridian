#pragma once
#include "loft.h"

namespace port {
struct Nightship : Yard {
 using Rib=loft::Rib;
 static constexpr float hull=.1f,canopy=.3f,lounge=.5f,blade=.65f,launch=.75f,nacelle=.9f;
 Nightship():Yard(20,41957){}
 template<size_t N> void skin(const Rib (&k)[N],V shift,int steps,int sides,U mat,float shade){
    m.seed=shade;
    loft::skin(k,steps,sides,[&](const loft::Patch& q){
       V p[4],n[4];
       for(int j=0;j<4;j++){
          p[j]=shift+v(q.at[j].z,q.at[j].y,q.at[j].x);
          n[j]=v(q.normal[j].z,q.normal[j].y,q.normal[j].x);
       }
       for(int j:{0,2})if(len(cross(p[j+1]-p[j],p[(j+2)&3]-p[j]))>1.e-3f)
          m.smoothTri(p[j],p[j+1],p[(j+2)&3],mat,n[j],n[j+1],n[(j+2)&3]);
    });
 }
 void ring(V c,float x0,float r0,float x1,float r1,U mat,float shade){
    constexpr int sides=40;
    m.seed=shade;
    auto at=[&](int j,float x,float r){float a=2*PI*j/sides;return c+v(x,r*sinf(a),r*cosf(a));};
    for(int j=0;j<sides;j++){
       m.tri(at(j,x0,r0),at(j+1,x0,r0),r1>0?at(j+1,x1,r1):c+X*x1,mat);
       if(r1>0)m.tri(at(j+1,x1,r1),at(j,x1,r1),at(j,x0,r0),mat);
    }
 }
 void exhaust(V c,float r){
    ring(c,-3.4f,1.05f*r,1.2f,r,PORT_BRONZE,.7f);
    ring(c,1.2f,r,1.2f,.87f*r,PORT_BRONZE,.9f);
    ring(c,1.2f,.87f*r,-5.2f,.8f*r,PORT_DARK,.2f);
    ring(c,-5.2f,.8f*r,-5.2f,.4f*r,PORT_MOTOR,.6f);
    ring(c,-5.2f,.4f*r,-5.2f,0,PORT_MOTOR,.6f);
    constexpr int petals=16,vanes=11;
    auto at=[&](float a,float q,float x){return c+v(x,q*r*sinf(a),q*r*cosf(a));};
    for(int j=0;j<petals;j++){
       float a=(j+.1f)*2*PI/petals,b=(j+.9f)*2*PI/petals;
       m.seed=.55f;
       m.quad(at(a,.99f,1),at(b,.99f,1),at(b-.05f,.88f,4.4f),at(a+.05f,.88f,4.4f),PORT_BRONZE);
       m.seed=.35f;
       m.quad(at(a,.95f,1),at(b,.95f,1),at(b-.05f,.85f,4.4f),at(a+.05f,.85f,4.4f),PORT_DARK);
    }
    m.seed=.6f;
    for(int j=0;j<vanes;j++){
       float a=j*2*PI/vanes;
       m.quad(at(a,.16f,-2.6f),at(a+.14f,.82f,-1.8f),at(a+.36f,.82f,-3.2f),at(a+.5f,.16f,-3.4f),PORT_DARK);
    }
 }
 void line(float from,float to,float lift,float r,U mat,float shade){
    const int n=int((to-from)/5);
    for(int s:{-1,1})for(int j=0;j<n;j++){
       auto at=[&](float t){
          float x=mix(from,to,t),y=nightliner::sheer(x)+lift;
          return v(x,y,s*(breadth(x,y)+.15f));
       };
       round(at(float(j)/n),at(float(j+1)/n),r,r,mat,shade,8);
    }
 }
 static constexpr Rib shell[]={{-157,.3f,15.2f,16.2f,2},{-152,1.7f,11.6f,16.4f,2},{-142,4.7f,5.6f,16.f,2.1f},{-124,10,-2.2f,15.2f,2.3f},
    {-98,16.2f,-9.2f,14.2f,2.6f},{-58,21.6f,-14.4f,12.8f,3},{-6,23.4f,-16.4f,11.8f,3.2f},{44,22.8f,-15.8f,11.4f,3.2f},{90,19.6f,-12.6f,11.6f,3},
    {122,15,-7.8f,11.8f,2.6f},{142,11,-4.6f,11.6f,2.2f},{149,9.2f,-3.6f,10.9f,2}};
 static float breadth(float x,float y){
    Rib r=loft::rib(shell,x);
    float h=fminf(1,fabsf(2*(y-.5f*(r.lo+r.hi))/(r.hi-r.lo)));
    return r.w*powf(1-powf(h,r.power),1/r.power);
 }
 void body(){
    skin(shell,V{},4,64,PORT_TILE,hull);
    static constexpr Rib upper[]={{-118,.7f,11.8f,14.6f,2},{-112,4.6f,9.6f,17.2f,2.1f},{-98,9.6f,5,19.8f,2.3f},{-74,14,-.4f,22.6f,2.6f},
       {-34,17,-3.9f,23.6f,2.8f},{10,17.4f,-5.5f,23,2.8f},{52,16,-3.6f,21,2.7f},{88,12.4f,.8f,17.4f,2.5f},
       {114,7.8f,5.4f,14.6f,2.3f},{131,3.3f,8,13,2.1f},{137,.7f,9.8f,11.6f,2}};
    skin(upper,V{},4,56,PORT_TILE,canopy);
    static constexpr Rib crest[]={{-72,.6f,20,22,2},{-66,3.4f,18.6f,24.6f,2.1f},{-50,6.8f,17.4f,27,2.3f},{-14,8.2f,16.4f,27.8f,2.4f},
       {22,7.2f,16,26.4f,2.3f},{46,3.6f,16.6f,22.8f,2.1f},{53,.6f,18.2f,20,2}};
    skin(crest,V{},4,40,PORT_GLASS,lounge);
    line(-140,143,.1f,.5f,PORT_BRONZE,.8f);
    line(-118,122,-6.6f,.36f,PORT_BRONZE,.6f);
    m.seed=.6f;
    for(int s:{-1,1}){
       bar(v(-91,18.4f,0),v(-88,18,s*13.f),1.7f,PORT_BRONZE,.5f);
       static constexpr Rib cab[]={{-94,.4f,17.2f,18.6f,2},{-91,1.9f,16.2f,19.6f,2.4f},{-86,2.1f,16.2f,19.6f,2.4f},{-80,.5f,17.2f,18.8f,2}};
       skin(cab,Z*(s*13.4f),2,16,PORT_GLASS,lounge);
       box(v(-88,19.7f,s*13.4f),v(1.8f,1.7f,1.8f),PORT_NAV,s>0?.1f:.3f);
    }
 }
 void horn(int side){
    auto lead=[](float t){return v(58+66*sinf(t*PI*.5f),9+40*(1-cosf(t*PI*.5f)),0);};
    auto edge=[&](float t,float along,int face){
       float chord=mix(35.f,2.4f,powf(t,.72f));
       return lead(t)+v(chord*along,-.12f*chord*along,side*(4.6f+9.5f*t*t)+face*mix(1.9f,.5f,t)*powf(sinf(PI*powf(along,.62f)),.7f));
    };
    m.seed=blade;
    constexpr int rows=16,chords=10;
    for(int face:{-1,1})for(int j=0;j<rows;j++)for(int i=0;i<chords;i++){
       float a=float(j)/rows,b=float(j+1)/rows,c=float(i)/chords,e=float(i+1)/chords;
       auto normal=[&](float t,float u){
          u=fminf(.97f,fmaxf(.03f,u));t=fminf(.98f,fmaxf(.02f,t));
          return unit(cross(edge(t,u+.02f,face)-edge(t,u-.02f,face),edge(t+.02f,u,face)-edge(t-.02f,u,face)))*float(-face);
       };
       V p[]={edge(a,c,face),edge(a,e,face),edge(b,e,face),edge(b,c,face)},n[]={normal(a,c),normal(a,e),normal(b,e),normal(b,c)};
       for(int k:{0,2})if(len(cross(p[k+1]-p[k],p[(k+2)&3]-p[k]))>1.e-3f)
          m.smoothTri(p[k],p[k+1],p[(k+2)&3],PORT_TILE,n[k],n[k+1],n[(k+2)&3]);
    }
    for(int j=2;j<rows;j++)round(edge(float(j)/rows,0,1),edge(float(j+1)/rows,0,1),.5f,.5f,PORT_BRONZE,.8f,8);
    V tip=edge(1,.5f,0);
    round(tip-Y*1.5f,tip+Y*5.5f,.6f,.12f,PORT_BRONZE,.9f,8);
    box(tip,rgb(1.7f),PORT_NAV,side>0?.6f:.9f);
 }
 void engines(){
    exhaust(nightliner::engine(0),7.6f);
    for(int s:{-1,1}){
       V c=nightliner::engine(s);
       static constexpr Rib pod[]={{-138,.6f,-.6f,.6f,2},{-126,3.2f,-3.4f,3.2f,2},{-104,6,-6.4f,6,2},{-74,8,-8.4f,8,2},
          {-40,8.7f,-8.7f,8.7f,2},{-14,7.8f,-7.8f,7.8f,2},{-2,7,-7,7,2}};
       skin(pod,c,4,40,PORT_TILE,nacelle);
       exhaust(c,6.7f);
    }
 }
 void gear(){
    for(int s:{-1,1})for(float x:{-70.f,-8.f,54.f}){
       static constexpr Rib fairing[]={{-19,.5f,-.6f,.6f,2},{-12,3.2f,-2.6f,2.6f,2.2f},{7,3.7f,-3,3,2.4f},{19,.5f,-.6f,.6f,2}};
       V hip=v(x,x==-8?-14.4f:-12.6f,s*10.5f);
       skin(fairing,hip,3,20,PORT_TILE,hull);
       for(int j:{-1,1})round(hip+v(5.f*j,-1,0),hip+v(5.4f*j,-5.2f,0),1.1f,.8f,PORT_BRONZE,.5f,10);
       static constexpr Rib pad[]={{-10,.8f,-5.9f,-5.f,2.6f},{-8,2.8f,-6.3f,-4.7f,3},{8,2.8f,-6.3f,-4.7f,3},{10,.8f,-5.9f,-5.f,2.6f}};
       skin(pad,hip,2,16,PORT_DARK,.6f);
    }
 }
 void tenders(){
    using namespace nightliner;
    for(int s:{-1,1})for(int j=0;j<boats;j++){
       float x=firstBoat+boatPitch*j,y=sheer(x)+boatLift,wall=breadth(x,sheer(x)-1),z=s*(wall+1.2f);
       static constexpr Rib boat[]={{-6.2f,.3f,-.2f,.7f,2},{-5.2f,1.2f,-1.1f,1.1f,2.2f},{-2.6f,1.75f,-1.5f,1.5f,2.6f},{2.6f,1.75f,-1.5f,1.5f,2.6f},{5.2f,1.3f,-1.2f,1.1f,2.4f},{6.2f,.5f,-.5f,.6f,2}};
       skin(boat,v(x,y,z),2,18,PORT_TILE,launch);
       for(int k:{-1,1}){
          V foot=v(x+3.4f*k,y-1.6f,s*(wall-.8f)),knee=v(x+3.4f*k,y+2.3f,s*(wall-.2f));
          round(foot,knee,.4f,.34f,PORT_BRONZE,.7f,8);
          round(knee,v(x+3.4f*k,y+2.5f,z),.34f,.28f,PORT_BRONZE,.7f,8);
       }
    }
 }
 void build(){body();horn(-1);horn(1);engines();gear();tenders();}
};
}
