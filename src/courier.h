#pragma once
#include "bodywork.h"
#include "loft.h"

namespace coachwork {
struct Courier : Bodywork {
 static constexpr float units=1.97f;
 using Rib=loft::Rib;
 template<size_t N> void skin(const Rib (&k)[N],float side,int steps,int facets,U mat){
    loft::skin(k,steps,facets,[&](const loft::Patch& q){
       V p[4];
       for(int j=0;j<4;j++)p[j]=pos(side+q.at[j].x,q.at[j].y,q.at[j].z);
       m.smoothTri(p[0],p[1],p[2],mat,q.normal[0],q.normal[1],q.normal[2]);
       m.smoothTri(p[2],p[3],p[0],mat,q.normal[2],q.normal[3],q.normal[0]);
    });
 }
 void cap(Rib k,float side,int facets,U mat){
    auto at=[&](int n){V q=loft::around(k,(n+.5f)*2*PI/facets);return pos(side+q.x,q.y,q.z);};
    for(int n=0;n<facets;n++)m.tri(pos(side,.5f*(k.lo+k.hi),k.z),at(n),at(n+1),mat);
 }
 void ring(float x,float z0,float r0,float z1,float r1,U mat){
    constexpr int facets=32;
    for(int n=0;n<facets;n++){
       auto at=[&](int i,float r,float z){float a=i*2*PI/facets;return pos(x+r*cosf(a),parcelAxle+r*sinf(a),z);};
       if(r1>0)m.quad(at(n,r0,z0),at(n+1,r0,z0),at(n+1,r1,z1),at(n,r1,z1),mat);
       else m.tri(at(n,r0,z0),at(n+1,r0,z0),pos(x,parcelAxle,z1),mat);
    }
 }
 void body(){
    static constexpr Rib cabin[]={{2.86f,.05f,-.19f,-.11f,2},{2.8f,.17f,-.25f,-.05f,2.2f},{2.68f,.3f,-.29f,.02f,2.3f},{2.35f,.5f,-.34f,.12f,2.5f},
       {1.8f,.68f,-.37f,.24f,2.8f},{1.3f,.77f,-.39f,.38f,3.1f},{.85f,.82f,-.4f,.6f,3.3f},{.4f,.84f,-.4f,.735f,3.4f},
       {-.4f,.85f,-.4f,.8f,3.5f},{-1.4f,.845f,-.39f,.795f,3.5f},{-2.1f,.81f,-.37f,.75f,3.5f},{-2.44f,.77f,-.34f,.705f,3.5f},
       {-2.51f,.72f,-.3f,.66f,3.5f}};
    skin(cabin,0,4,56,BODY);
    cap(cabin[std::size(cabin)-1],0,56,INK);
    cap(cabin[0],0,56,BODY);
 }
 void doors(){
    for(int s:{-1,1}){
       plate(s*.29f,.18f,-2.525f,.53f,.66f,.05f,LACQUER);
       for(float h:{-.06f,.18f,.42f}){
          line(pos(s*.575f,h-.05f,-2.572f),pos(s*.575f,h+.05f,-2.572f),.022f,ALLOY,10);
          plate(s*.485f,h,-2.557f,.17f,.042f,.018f,ALLOY);
          plate(s*.1f,h+.02f,-2.562f,.075f,.045f,.028f,HULL);
       }
       line(pos(s*.1f,-.14f,-2.578f),pos(s*.1f,.5f,-2.578f),.014f,ALLOY,10);
       bar(pos(s*.1f,.08f,-2.6f),pos(s*(s>0?.3f:.24f),s>0?.05f:.03f,-2.605f),.03f,BRASS);
       plate(s*.6f,.2f,-2.525f,.05f,.62f,.04f,HULL);
    }
    plate(0,.575f,-2.54f,1.16f,.055f,.05f,TAIL);
    plate(0,-.225f,-2.54f,1.2f,.1f,.09f,HULL);
    for(int s:{-1,1})plate(s*.5f,-.225f,-2.59f,.14f,.045f,.02f,TAIL);
    plate(0,-.225f,-2.59f,.3f,.05f,.02f,WARM);
 }
 void engine(int s){
    static constexpr Rib cowl[]={{.7f,.235f,-.445f,.025f,2},{.68f,.27f,-.48f,.06f,2},{.58f,.305f,-.515f,.095f,2},{.2f,.335f,-.545f,.125f,2.1f},
       {-.9f,.34f,-.55f,.13f,2.2f},{-1.8f,.325f,-.535f,.115f,2.1f},{-2.4f,.285f,-.495f,.075f,2},{-2.7f,.255f,-.465f,.045f,2}};
    float x=s*parcelBoom;
    skin(cowl,x,3,32,BODY);
    ring(x,.7f,.235f,.36f,.2f,INK);
    ring(x,.36f,.2f,.36f,.07f,INK);
    ring(x,.36f,.07f,.52f,0,ALLOY);
    for(int j=0;j<9;j++){float a=j*2*PI/9;bar(pos(x+.06f*cosf(a),parcelAxle+.06f*sinf(a),.38f),pos(x+.2f*cosf(a+.3f),parcelAxle+.2f*sinf(a+.3f),.38f),.045f,ALLOY);}
    ring(x,-2.7f,.255f,-2.7f,.222f,INK);
    ring(x,-2.7f,.222f,-2.16f,.2f,INK);
    ring(x,-2.16f,.2f,-2.16f,.1f,ENGINE);
    ring(x,-2.16f,.1f,-2.16f,0,ENGINE);
    constexpr int petals=14,vanes=9;
    auto at=[&](float a,float r,float z){return pos(x+r*cosf(a),parcelAxle+r*sinf(a),z);};
    for(int j=0;j<petals;j++){
       float a=(j+.05f)*2*PI/petals,b=(j+.95f)*2*PI/petals,c=.5f*(a+b);
       V root[]={at(a,.262f,-2.62f),at(c,.268f,-2.62f),at(b,.262f,-2.62f)},tip[]={at(a+.05f,.216f,-2.86f),at(c,.222f,-2.88f),at(b-.05f,.216f,-2.86f)};
       V under[]={at(a,.236f,-2.62f),at(c,.236f,-2.62f),at(b,.236f,-2.62f)},lip[]={at(a+.05f,.204f,-2.86f),at(c,.206f,-2.88f),at(b-.05f,.204f,-2.86f)};
       for(int k=0;k<2;k++){
          m.quad(root[k],root[k+1],tip[k+1],tip[k],ALLOY);
          m.quad(under[k],under[k+1],lip[k+1],lip[k],INK);
          m.quad(tip[k],tip[k+1],lip[k+1],lip[k],ALLOY);
       }
       m.quad(root[0],tip[0],lip[0],under[0],ALLOY);
       m.quad(root[2],tip[2],lip[2],under[2],ALLOY);
    }
    for(int j=0;j<vanes;j++){
       float a=j*2*PI/vanes;
       V p[]={at(a,.035f,-2.36f),at(a+.16f,.2f,-2.44f),at(a+.4f,.2f,-2.3f),at(a+.55f,.035f,-2.28f)};
       m.quad(p[0],p[1],p[2],p[3],HULL);
    }
    plate(s*.86f,-.24f,-.92f,.26f,.24f,2.7f,INK);
 }
 void fin(int s){
    V root[]={pos(s*1.12f,.03f,-1.98f),pos(s*1.12f,.03f,-2.66f)};
    V tip[]={pos(s*1.34f,.5f,-2.62f),pos(s*1.34f,.5f,-2.97f)};
    V thick=x*.05f;
    for(V side:{thick,-thick})m.quad(root[0]+side,root[1]+side,tip[1]+side*.5f,tip[0]+side*.5f,BODY);
    m.quad(root[0]-thick,root[0]+thick,tip[0]+thick*.5f,tip[0]-thick*.5f,HULL);
    m.quad(root[1]-thick,root[1]+thick,tip[1]+thick*.5f,tip[1]-thick*.5f,INK);
    m.quad(tip[0]-thick*.5f,tip[0]+thick*.5f,tip[1]+thick*.5f,tip[1]-thick*.5f,LACQUER);
    bar(mix(root[1],tip[1],.62f),mix(root[1],tip[1],.96f),.05f,TAIL);
 }
 void build(){
    body();doors();
    for(int s:{-1,1}){engine(s);fin(s);}
    Cut keel[]={{1.5f,.12f,-.4f,-.34f,.02f},{.7f,.42f,-.49f,-.36f,.04f},{-1.9f,.46f,-.49f,-.34f,.04f},{-2.4f,.36f,-.38f,-.3f,.03f}};
    for(int j=0;j<3;j++)shell(keel[j],keel[j+1],{HULL,HULL,HULL,INK});
    for(int s:{-1,1}){
       for(int j=0;j<2;j++)plate(s*.3f,-.5f,.1f-1.4f*j,.2f,.03f,.8f,DRIVE);
       for(float h:{.12f,.4f}){
          line(pos(s*.832f,h-.05f,-1.65f),pos(s*.832f,h+.05f,-1.65f),.018f,ALLOY,10);
          plate(s*.827f,h,-1.705f,.02f,.05f,.1f,ALLOY);
       }
       bar(pos(s*.858f,.2f,-2.f),pos(s*.858f,.34f,-2.f),.024f,BRASS);
       for(float h:{.2f,.34f})bar(pos(s*.81f,h,-2.f),pos(s*.862f,h,-2.f),.024f,BRASS);
    }
 }
};
}
