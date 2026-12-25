#pragma once
#include "patrol.h"
#include "portrait.h"

namespace underworld {
struct Officer : wardrobe::Form {
 const Beat& beat;
 int id;
 float t;
 Stance pose;
 Officer(Mesh& dst,const Beat& b,int which,float seconds)
 :wardrobe::Form{{dst,b.world(rgb(0),seconds),b.height,cosf(b.heading),sinf(b.heading)}},
  beat(b),id(which),t(seconds),pose(b,which,t){}

 void plate(V o,V x,V y,V z,U mat){
   V a=world(o);
   x=rotate(x)*height;y=rotate(y)*height;z=rotate(z)*height;
   m.panel(a+x,y,z,mat);m.panel(a-x,z,y,mat);m.panel(a+y,z,x,mat);
   m.panel(a-y,x,z,mat);m.panel(a+z,x,y,mat);m.panel(a-z,y,x,mat);
 }
 void bar(V a,V b,float r,U mat){m.beam(world(a),world(b),height*r,mat);}
 void ring(V a,V b,float r,U mat,int steps=12){m.tube(world(a),world(b),r*height,r*height,mat,steps);}
 void badge(V o,V r,V up,V n){
   auto p=[&](float x,float y){return world(o+r*x+up*y);};
   for(int s:{-1,1}){
     m.quad(p(0,-1),p(s*.76f,-.41f),p(s*.97f,.74f),p(0,.95f),PATROL_RUBBER);
     m.quad(p(0,-.793f)+n,p(s*.638f,-.33f)+n,p(s*.802f,.61f)+n,p(0,.797f)+n,PATROL_TAPE);
     m.quad(p(0,-.52f)+n*2,p(s*.411f,-.19f)+n*2,p(s*.546f,.423f)+n*2,p(0,.59f)+n*2,PATROL_SHELL);
   }
   m.panel(p(0,.139f)+n*3,rotate(r)*(.113f*height),rotate(up)*(.34f*height),PATROL_COBALT);
 }
 void helmet(){
   V front=pose.sightLine(),up=pose.headTop(),across=cross(up,front);
   V o=pose.visor();
   auto face=[&](float x,float y,float z){return o+across*x+up*y+front*z;};
   section(pose.neck-Y*.034f,o-up*.029f,.042f,.037f,PATROL_COAT,1.055f,16);
   float blink=0;
   for(float second:{85.89f,87.97f,92.44f,96.34f}){
     float wait=fabsf(t-second-(id?.561f:0.f));
     blink=fmaxf(blink,ease(.086f,.006f,wait));
   }
   float watch=ease(85.843f,86.253f,t)*(1-ease(87.44f,87.91f,t));
   float glance=id?.516f*pose.scan:.83f*(1-watch)-.84f*ease(85.888f,86.07f,t)*(1-ease(86.106f,86.393f,t));
   wardrobe::Portrait person{static_cast<wardrobe::Form&>(*this)};
   person.face(o,pose.turn,pose.tilt,id?.33f:.671f,id?.267f:.316f,id?2:3,blink,
               glance,id?-.49f*pose.scan:watch*.247f,id?.44f:.691f,8301+id,false,id?.162f:.721f*watch);
   m.seed=patrolFinish(id);
   auto shell=[&](int j,float s,float c){
     float brow=ease(-.22f,.773f,c);
     float cut=-.031f+.055f*brow+.003f*c;
     float heightCurve=mix(cut,.048f,ease(0,5,float(j)));
     float y=j<=5?heightCurve:j==6?.059f:j==7?.071f:j==8?.078f:.081f;
     constexpr float breadth[]={.051f,.055f,.057f,.058f,.057f,.054f,.05f,.04f,.026f,.011f};
     constexpr float depth[]={.064f,.07f,.074f,.075f,.074f,.071f,.066f,.055f,.038f,.015f};
     float vent=ease(.87f,.966f,fabsf(s))*ease(.051f,.024f,y);
     float spine=ease(.294f,.185f,fabsf(s))*ease(.021f,.064f,y);
     return face(s*(breadth[j]-.002f*vent),y+.0026f*spine,
                 -.008f+c*(depth[j]+.001f*spine));
   };
   loft<48>(9,PATROL_SHELL,[&](int j,float,float s,float c){return shell(j,s,c);},false);
   oval<16>(face(0,.081f,-.008f),across*.015f,up*.004f,front*.021f,PATROL_SHELL,4);
   auto trim=[&](int band,int start,int count,U finish,float lift){
     auto p=[&](int row,int i){
       float a=PI*i/24;
       float s=sinf(a),c=cosf(a);
       return world(shell(row,s,c)+(across*s+front*c)*lift);
     };
     for(int i=start;i<start+count;i++)
       m.quad(p(band,i),p(band,i+1),p(band+1,i+1),p(band+1,i),finish);
   };
   trim(0,0,48,PATROL_RUBBER,.0006f);
   trim(1,0,48,PATROL_VISOR,.0008f);
   trim(2,0,48,PATROL_RUBBER,.0006f);
   trim(3,10,28,PATROL_TAPE,.0008f);
   for(int s:{-1,1}){
     int k=s<0?-9:5;
     for(int j=3;j<=6;j++)trim(j,k,4,PATROL_COBALT,.00088f);
     for(int j=3;j<=5;j++)trim(j,k+(s>0?3:0),1,PATROL_ALLOY,.0011f);
     for(int i=0;i<3;i++){
       V first=face(s*(.055f-.0026f*i),.029f+.0062f*i,-.028f);
       V end=first-front*.014f+across*(-s*.0062f)+up*.005f;
       bar(first,end,.0029f,PATROL_RUBBER);
     }
   }
   V mount=face(0,.043f,.064f);
   plate(mount,across*.0124f,up*.012f,front*.0022f,PATROL_SHELL);
   badge(mount+front*.0026f,across*.009f,up*.011f,rotate(front)*(.00065f*height));
   for(int s:{-1,1}){
     V outward=across*float(s);
     ring(face(s*.044f,-.012f,-.008f),face(s*.057f,-.012f,-.008f),.021f,PATROL_RUBBER,18);
     ring(face(s*.057f,-.012f,-.008f),face(s*.064f,-.012f,-.008f),.016f,PATROL_COBALT,18);
     ring(face(s*.064f,-.012f,-.008f),face(s*.066f,-.012f,-.008f),.012f,PATROL_RUBBER,14);
     plate(face(s*.066f,-.012f,-.008f),outward*.0015f,up*.0027f,front*.009f,PATROL_COBALT);
     bar(face(s*.055f,.016f,-.011f),face(s*.057f,-.008f,-.015f),.009f,PATROL_RUBBER);
   }
   V mic=face(-.027f,-.038f,.061f);
   V bend=face(-.055f,-.034f,.037f);
   ring(face(-.062f,-.016f,0),bend,.0027f,PATROL_SHELL,7);
   ring(bend,mic,.0027f,PATROL_SHELL,7);
   oval<10>(mic,across*.008f,up*.005f,front*.006f,PATROL_RUBBER,4);
   plate(face(-.027f,-.038f,.067f),across*.003f,up*.0012f,front*.0007f,PATROL_LENS);
   if(id==0){
     V base=face(-.059f,-.006f,-.019f),end=face(-.068f,.063f,-.033f);
     ring(base,end,.002f,PATROL_RUBBER,7);
     ring(end-up*.009f,end,.003f,PATROL_ALLOY,7);
   }
 }
 void bootLeg(int side){
   Boot b=bootAt(beat,side,t);
   V ankle=b.ankle(),hip=pose.hip(side);
   V knee=joint(hip,ankle,v(side*.082f,0,1),.25f,.243f);
   float twist=side*pose.twist;
   sleeve<16>(hip+Y*.018f,knee,.064f,.041f,PATROL_COAT,.69f,twist);
   sleeve<14>(knee,ankle,.043f,.031f,PATROL_COAT,.87f,-twist);
   bead<14>(knee,v(.043f,.048f,.046f),PATROL_COAT);
   V shin=unit(knee-ankle),fwd=cross(X,shin);
   oval<14>(knee+fwd*.03f,X*.039f,shin*.05f,fwd*.022f,PATROL_SHELL,7);
   for(int k:{-1,1})bar(knee+fwd*.051f+shin*(k*.013f)-X*.022f,
                          knee+fwd*.051f+shin*(k*.013f)+X*.022f,.004f,PATROL_RUBBER);
   sleeve<14>(ankle-Y*.008f,ankle+shin*.131f,.034f,.041f,PATROL_RUBBER,.18f,twist);
   sleeve<14>(ankle+shin*.122f,ankle+shin*.146f,.044f,.043f,PATROL_ALLOY,.02f,0);
   struct Last{float y,width,heel,nose;};
   const Last shape[]={
     {0,.031f,-.043f,.103f},{.006f,.034f,-.046f,.108f},{.012f,.034f,-.046f,.108f},
     {.015f,.033f,-.043f,.106f},{.025f,.032f,-.042f,.104f},{.035f,.03f,-.04f,.097f},
     {.042f,.029f,-.036f,.077f},{.054f,.027f,-.034f,.046f},{.071f,.026f,-.033f,.034f}};
   loft<18>(8,PATROL_RUBBER,[&](int j,float,float s,float c){
     const auto& a=shape[j];
     return b.at(s*a.width*(1+.21f*c*c),a.y,mix(a.heel,a.nose,.5f+.5f*c));
   });
   for(int k=0;k<3;k++){
     V a=b.at(0,.041f+k*.009f,.08f-k*.018f);
     cord(a-X*.02f,a+X*.02f,.0026f,PATROL_ALLOY);
   }
   if(id)return;
   V leg=unit(hip-knee),p=mix(knee,hip,.65f)+X*(side*.059f);
   V z=unit(cross(X,leg)),x=cross(leg,z);
   plate(p,x*.013f,leg*.052f,z*.04f,PATROL_SHELL);
   plate(p+leg*.027f,x*.0155f,leg*.017f,z*.042f,PATROL_RUBBER);
   plate(p+leg*.023f+x*(side*.016f),x*.002f,leg*.005f,z*.021f,PATROL_COBALT);
 }
 void arm(int s){
   V a=pose.shoulder(s),w=pose.wrist(s,id);
   V elbow=pose.elbow(s,id);
   float swing=s*pose.twist;
   sleeve<16>(a,elbow,.038f,.032f,PATROL_COAT,.69f,-swing);
   bead<12>(elbow,v(.031f,.033f,.031f),PATROL_COAT);
   sleeve<14>(elbow,w,.032f,.023f,PATROL_COAT,.84f,swing);
   sleeve<14>(mix(elbow,w,.38f),mix(elbow,w,.87f),.033f,.028f,PATROL_SHELL,.1f,0);
   sleeve<14>(mix(elbow,w,.78f),mix(elbow,w,.84f),.03f,.03f,PATROL_TAPE,.01f,0);
   V h=unit(a-elbow),f=unit(cross(X,h)),r=cross(h,f);
   V out=r*float(s);
   V seam=a+h*.003f;
   loft<24>(8,PATROL_COAT,[&](int j,float angle,float sine,float cosine){
     float u=j*.125f;
     float rounding=1-.53f*ease(.62f,1,u);
     float width=(.036f+.006f*sinf(u*PI))*rounding;
     float crease=.0015f*sinf(angle*7+swing+2*u);
     return seam+h*mix(-.067f,.028f,u)+(r*sine+f*(1.105f*cosine))*(width+crease)-out*(.01f*u);
   });
   auto panel=[&](int row,int i,float raise){
     float u=row/9.f,w=i/18.f;
     float angle=(w-.5f)*3.968f;
     float sine=sinf(angle),cosine=cosf(angle);
     float shoulder=.043f-.016f*ease(.67f,1,u);
     V normal=out*cosine+f*sine;
     float high=.031f-.011f*sine*sine;
     float low=-.054f+.019f*ease(.42f,1,fabsf(sine));
     V p=seam+h*mix(low,high,u)+out*(cosine*shoulder-.008f*u)+f*(sine*(shoulder+.003f));
     return p+normal*raise;
   };
   for(int j=0;j<9;j++)for(int k=0;k<18;k++){
     U finish=j==0||j==8||k==0||k==17?PATROL_RUBBER:k<=3||k>=14?PATROL_COBALT:PATROL_SHELL;
     if(j==1&&(k==4||k==13))finish=PATROL_TAPE;
     V q=panel(j,k,0),b=panel(j,k+1,0);
     m.quad(world(q),world(b),world(panel(j+1,k+1,0)),world(panel(j+1,k,0)),finish);
     if(!j)m.quad(world(b),world(q),world(panel(0,k,-.008f)),world(panel(0,k+1,-.008f)),PATROL_RUBBER);
   }
   badge(seam+out*.043f-h*.015f,f*.016f,h*.018f,rotate(out)*(.00073f*height));
   for(int k:{-1,1}){
     V pin=panel(2,k<0?4:14,.0003f);
     ring(pin-out*.0014f,pin+out*.0014f,.0028f,PATROL_ALLOY,7);
   }
   sleeve<16>(a-h*.065f,a-h*.077f,.042f,.041f,PATROL_RUBBER,.13f,swing);
   V d=unit(w-elbow),b=unit(cross(d,X)),u=cross(b,d);
   V palm=w+d*.027f;
   oval<14>(palm,u*.016f,-d*.038f,b*.026f,PATROL_RUBBER,7);
   plate(palm+u*(s*.014f),u*.004f,-d*.019f,b*.016f,PATROL_SHELL);
   for(int k=0;k<4;k++){
     V p=palm+b*(.011f*k-.0165f)+d*.018f;
     V q=p+d*(.026f-.004f*abs(k-2))-u*(s*.004f),tip=q+d*.01f-u*(s*.014f);
     section(p,q,.0066f,.0057f,PATROL_RUBBER,1,7);
     section(q,tip,.0057f,.0047f,PATROL_RUBBER,1,7);
   }
   if(id&&s>0){
     V above=palm+b*.016f+u*.026f;
     V sight=unit(u*.87f+b*.49f),barrel=unit(cross(d,sight));
     plate(above,sight*.014f,barrel*.019f,d*.052f,PATROL_RUBBER);
     plate(above+sight*.014f,barrel*.015f,d*.047f,sight*.006f,PATROL_ALLOY);
     plate(above+sight*.021f,barrel*.011f,d*.037f,sight*.003f,PATROL_VISOR);
     for(int k=0;k<2;k++){
       plate(above+sight*.024f+d*(.022f-.013f*k),barrel*.009f,d*.002f,sight*.001f,PATROL_LENS);
     }
   }
   V thumb=palm+b*.021f;
   section(thumb,thumb+d*.026f-u*(s*.02f),.008f,.006f,PATROL_RUBBER);
 }
 void jacket(){
   V front=pose.front,r=pose.right;
   float size=id?.933f:1;
   struct Cut{float h,x,z;};
   const Cut rows[]={
    {-.086f,.132f,.108f},{-.079f,.135f,.105f},{-.052f,.13f,.106f},
    {.005f,.124f,.097f},{.044f,.113f,.087f},{.092f,.108f,.08f},
    {.135f,.109f,.074f},{.16f,.114f,.083f},{.204f,.12f,.09f},
    {.221f,.123f,.088f},{.253f,.111f,.079f},{.268f,.088f,.063f},
    {.28f,.062f,.059f},{.304f,.058f,.056f}};
   auto p=[&](int j,float a,float s,float c){
     const auto& row=rows[j];
     float drape=ease(.081f,-.062f,row.h);
     V origin=pose.pelvis+Y*row.h+(pose.neck-pose.pelvis-Y*.3f)*(row.h/.3f);
     float wave=.0038f*sinf(a*8+row.h*4+id)+.0023f*sinf(a*13+2*row.h+pose.sway*.5f);
     V panel=r*(s*(size*row.x+wave))+front*(c*(row.z+wave));
     panel.z+=drape*(s*pose.twist*.043f-.008f);
     panel.y+=drape*.006f*sinf(4*a+pose.sway)-s*.004f*pose.sway;
     return origin+panel;
   };
   loft<32>(13,PATROL_COAT,p);
   auto strip=[&](int start,int end,float x0,float x1,float extra,U mat){
     for(int j=start;j<end;j++){
       auto loc=[&](int k,float a){
          return world(p(k,a,sinf(a),cosf(a))+(front*cosf(a)+r*sinf(a))*extra);
       };
       m.quad(loc(j,x0),loc(j,x1),loc(j+1,x1),loc(j+1,x0),mat);
     }
   };
   for(int j=0;j<32;j++){
     float a=PI*j/16.f;
     strip(9,11,a,a+PI/16,.003f,PATROL_COBALT);
     strip(11,12,a,a+PI/16,.003f,PATROL_RUBBER);
     strip(4,5,a,a+PI/16,.007f,PATROL_RUBBER);
     strip(8,9,a,a+PI/16,.003f,PATROL_SHELL);
   }
   strip(0,12,-.031f,.031f,.006f,PATROL_RUBBER);
   for(int s:{-1,1}){
     float a=s*.62f;
     strip(5,12,a-.106f,a+.106f,.009f,PATROL_RUBBER);
     strip(9,11,a-.064f,a+.064f,.011f,PATROL_TAPE);
     strip(8,9,a-.064f,a+.064f,.011f,PATROL_ALLOY);
     strip(7,8,a-.061f,a+.061f,.011f,PATROL_COBALT);
     strip(5,7,a-.053f,a+.053f,.011f,PATROL_TAPE);
     V q=pose.chest+front*.088f+r*(s*.046f)-Y*.043f;
     plate(q,r*.031f,Y*.043f,front*.009f,PATROL_SHELL);
     plate(q+front*.009f+Y*.017f,r*.031f,Y*.013f,front*.003f,PATROL_RUBBER);
     if(s>0)badge(q+front*.0122f,r*.016f,Y*.019f,rotate(front)*(.0009f*height));
     else {
       plate(q+front*.014f,r*.022f,Y*.031f,front*.007f,PATROL_RUBBER);
       for(int k=0;k<4;k++)plate(q+front*.021f+Y*(.013f-k*.006f),r*.016f,Y*.0012f,front*.0012f,PATROL_ALLOY);
       plate(q+front*.022f-Y*.016f,r*.006f,Y*.002f,front*.001f,PATROL_LENS);
       V end=q+Y*.034f+front*.012f;
       for(int i=1;i<=16;i++){
         float u=i/16.f;
         V point=q+Y*(.034f+.097f*u)+front*(.012f-.09f*u+.028f*sinf(u*PI))-r*(.028f*sinf(u*PI));
         cord(end,point,.0031f,PATROL_RUBBER);
         end=point;
       }
     }
   }
   V belt=pose.pelvis+Y*.068f+front*.012f;
   plate(belt+front*.09f,r*.028f,Y*.019f,front*.007f,PATROL_ALLOY);
   plate(belt+front*.097f,r*.013f,Y*.008f,front*.002f,PATROL_SHELL);
   for(int k=1;k<10;k++){
     float a=.62831853f*k;
     V out=front*cosf(a)+r*sinf(a),side=cross(Y,out);
     V q=belt+r*(size*.111f*sinf(a))+front*(.084f*cosf(a));
     plate(q,side*.022f,Y*.031f,out*.017f,PATROL_RUBBER);
     plate(q+Y*.017f+out*.008f,side*.023f,Y*.011f,out*.013f,PATROL_SHELL);
     plate(q+out*.021f+Y*.013f,side*.005f,Y*.006f,out*.002f,PATROL_ALLOY);
   }
   V rear=pose.chest-front*.095f;
   plate(rear,r*.078f,Y*.072f,front*.02f,PATROL_SHELL);
   plate(rear-front*.022f,r*.061f,Y*.019f,front*.003f,PATROL_TAPE);
   for(int k=-3;k<=3;k++){
     plate(rear-front*.026f+r*(.014f*k),r*.004f,Y*(.009f+.002f*(k%2)),front*.001f,PATROL_RUBBER);
   }
 }
 void splitCoat(){
   for(int s:{-1,1}){
     V hip=pose.hip(s),ankle=bootAt(beat,s,t).ankle();
     V knee=joint(hip,ankle,v(s*.082f,0,1),.25f,.243f);
     auto vertex=[&](int i,int j){
       float u=i/12.f,h=j/6.f;
       float a=mix(.63f,PI-.039f,u);
       float tail=.13f+.062f*sinf(.61f*PI*u);
       V anchor=pose.pelvis+v(.122f*s*sinf(a),.037f,.11f*cosf(a));
       float bias=.008f*sinf(t*5.7f+s+u*5);
       float fold=.007f*cosf(5*PI*u+.73f*h);
       V point=v(s*((.16f+fold)*sinf(a)+.045f*(1-u)+.018f),
                 pose.pelvis.y-tail+bias,
                 pose.pelvis.z+.142f*cosf(a)+.55f*(knee.z-hip.z)+bias-.014f);
       point.z+=.064f*(1-u);
       return mix(anchor,point,h)+X*(s*.013f*sinf(PI*h));
     };
     for(int j=0;j<6;j++)for(int i=0;i<12;i++){
       V a=vertex(i,j),b=vertex(i+1,j),c=vertex(i+1,j+1),d=vertex(i,j+1);
       m.quad(world(a),world(b),world(c),world(d),PATROL_COAT);
       if(i==0)cord(a,d,.002f,PATROL_RUBBER);
       if(j==5)cord(d,c,.0018f,PATROL_ALLOY);
     }
   }
 }
 void draw(){
   m.seed=patrolFinish(id);
   for(int s:{-1,1})bootLeg(s);
   jacket();
   if(id)splitCoat();
   for(int s:{-1,1})arm(s);
   helmet();
 }
};
}
