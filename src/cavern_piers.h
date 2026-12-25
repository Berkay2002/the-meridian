#pragma once
#include "cavern_colossus.h"

namespace cavern {
struct Pillar : Mason{
 float r,top;
 Pillar(Mesh& mesh,U seed,float detail,float radius,float height):Mason(mesh,seed,detail),r(radius),top(height){}
 static V spoke(float a,float out,float y){return v(cosf(a)*out,y,sinf(a)*out);}
 void ring(float inner,float outer,float y,float thick,int n,int skin,float missing=0,float from=0,float sweep=2*PI){
   float tone=some(.1f,.9f);
   int lost=0;
   for(int i=0;i<n;i++){
     if(lost){lost--;continue;}
     if(chance(missing)){lost=1+d.choose(4);continue;}
     float a=from+sweep*i/n,b=from+sweep*(i+1)/n;
     m.seed=keyed(skin,tone+some(-.1f,.1f));
     V p=spoke(a,inner,y),q=spoke(b,inner,y),u=spoke(a,outer,y),w=spoke(b,outer,y),drop=Y*thick;
     m.quad(p,q,w,u,CAVERN_MASS);m.quad(p-drop,u-drop,w-drop,q-drop,CAVERN_MASS);
     m.quad(u,w,w-drop,u-drop,CAVERN_MASS);m.quad(p,p-drop,q-drop,q,CAVERN_MASS);
     m.quad(p,u,u-drop,p-drop,CAVERN_MASS);m.quad(q,q-drop,w-drop,w,CAVERN_MASS);
   }
 }
 void gallery(float inner,float deep,float y,float missing){
   int n=36;
   int lost=0;
   for(int i=0;i<n;i++){
     float a=2*PI*i/n,b=2*PI*(i+1)/n;
     if(lost){lost--;if(chance(.5f*care))trail(spoke(a,inner+.5f*deep,y),some(6,34),.14f);continue;}
     if(chance(missing)){lost=1+d.choose(5);continue;}
     float saved=care;
     cut(STONE);
     V p=spoke(a,inner,y),q=spoke(b,inner,y),u=spoke(a,inner+deep,y),w=spoke(b,inner+deep,y),drop=Y*some(.7f,1.3f);
     m.quad(p,q,w,u,CAVERN_MASS);m.quad(p-drop,u-drop,w-drop,q-drop,CAVERN_MASS);m.quad(u,w,w-drop,u-drop,CAVERN_MASS);
     strut(spoke(a,inner+deep-.3f,y),spoke(a,inner+deep-.3f,y+1.6f),.35f);
     if(!chance(.18f))strut(spoke(a,inner+deep-.3f,y+1.6f),spoke(b,inner+deep-.3f,y+1.6f),.3f);
     if(i%2==0)strut(spoke(a,inner,y-1.1f*deep),spoke(a,inner+.86f*deep,y-.4f),.8f);
     if(chance(.34f))glowAt(spoke(a,inner+deep-.2f,y-1.4f),.8f,chance(.3f)?BULB:chance(.7f)?FROST:TUBE);
     care=saved;
   }
 }
 void shaftWall(float radius,int sides,float lo,float hi){
   std::vector<float> tone(sides);
   for(float& t:tone)t=some(0,1);
   float y=lo;
   while(y<hi-1){
     float h=fminf(hi-y,some(26,61));
     if(hi-y-h<14)h=hi-y;
     Plan p{rgb(0),0,radius,radius,sides};
     for(int k=0;k<sides;k++){
       float width;
       Frame f=side(p,k,y,width);
       float pick=d();
       if(pick<.5f)facade(f,width,h,d.choose(SKINS),tone[k]);
       else if(pick<.62f){
         slabOn(f,v(0,.5f*h,-3.2f),v(width,h,.3f),HOLLOW,0,.6f);
         for(int s:{-1,1})slabOn(f,v(s*(.5f*width-.6f),.5f*h,-1.6f),v(1.2f,h,3.2f),STONE);
         int floors=int(h/6.8f);
         for(int i=0;i<floors;i++)if(!chance(.3f))slabOn(f,v(some(-.1f,.1f)*width,(i+.5f)*h/floors,-1.6f),v(width*some(.5f,1),.7f,3.1f),STONE);
         slabOn(f,v(0,h-.7f,-1.4f),v(width,1.4f,3.4f),STONE);slabOn(f,v(0,.7f,-1.4f),v(width,1.4f,3.4f),STONE);
       }else{
         slabOn(f,v(0,.5f*h,-.1f),v(width,h,.2f),pick<.84f?STONE:STEEL,tone[k]-.1f,tone[k]+.1f);
         fittings(f,width,h);
       }
     }
     y+=h;
   }
 }
 void growths(V foot,float a,float w,float h){
   int count=int(h*w/62);
   for(int i=0;i<count;i++){
     float turn=a+some(-1.25f,1.25f),up=h*some(.03f,.93f),pick=d();
     Frame f=level(foot+spoke(turn,w*.96f,up),PI/2-turn);
     if(pick<.3f)slabOn(f,v(0,0,.2f),v(some(1.6f,3.8f),some(1.8f,6),.9f),chance(.6f)?STEEL:HOLLOW);
     else if(pick<.5f){
       m.seed=keyed(d.choose(SKINS),d());V size=v(some(3,5.6f),some(3,7.4f),some(2.4f,4.4f));
       block(f,v(0,0,.4f*size.z),size,CAVERN_WALL);
       slabOn(f,v(0,.5f*size.y+.2f,.42f*size.z),v(size.x+.9f,.4f,size.z+.8f),STEEL);slabOn(f,v(0,-.5f*size.y-.3f,.4f*size.z),v(size.x+.5f,.6f,size.z+.4f),STONE);
       strut(f.at(0,-.5f*size.y-some(2,4),-.2f),f.at(0,-.5f*size.y-.4f,.8f*size.z),.4f);
       if(chance(.24f))glowAt(f.at(.4f*size.x,-.5f*size.y-.9f,.9f*size.z),.5f,BULB);
     }else if(pick<.66f){float run=some(9,30);conduit(f.at(0,-.5f*run,.7f),f.at(0,.5f*run,.7f),some(.3f,.7f),6,6);}
     else if(pick<.8f){
       int bits=3+d.choose(4);
       for(int k=0;k<bits;k++)slabOn(f.tilted(Z,some(-.9f,.9f)),v(some(-1.4f,1.4f),some(-2.4f,2.4f),.1f),v(some(.5f,1.7f),some(1.4f,4.2f),.7f),HOLLOW,0,.3f);
       if(chance(.5f))trail(f.at(0,-1.5f,.6f),some(4,15),.1f);
     }else if(pick<.92f){float reach=some(2,5);strut(f.o,f.at(0,.6f,reach),.35f);trail(f.at(0,.6f,reach),some(6,28),.12f);}
     else balcony(f,0,0,some(3,6));
   }
 }
 void engaged(int count,float at,float thick,float from=0){
   for(int i=0;i<count;i++){
     float a=from+2*PI*(i+some(-.1f,.1f))/count,w=thick*some(.75f,1.15f);
     V axis=spoke(a,at,0);
     float y=0;
     int breakAt=chance(.42f)?int(some(2,7)):99;
     for(int k=0;y<top;k++){
       float h=fminf(top-y,some(34,74));
       if(k==breakAt){
         for(int j=0;j<7;j++)strut(axis+spoke(some(0,2*PI),w*some(.3f,.8f),y-2),axis+spoke(some(0,2*PI),w*some(.4f,1),y+some(5,16)),some(.4f,.9f));
         y+=h*some(.7f,1);
         torn({axis,a,w*.75f,w*.75f,8},y,9);
         continue;
       }
       column(axis+Y*y,axis+Y*(y+h),w,w*.965f,chance(.7f)?STONE:STEEL,12);
       column(axis+Y*(y+h-2.2f),axis+Y*(y+h),w*1.16f,w*1.16f,STEEL,12);
       int bands=int(h/some(9,17));
       for(int b=1;b<bands;b++)column(axis+Y*(y+h*b/bands),axis+Y*(y+h*b/bands+some(.5f,1.3f)),w*1.05f,w*1.05f,chance(.5f)?STEEL:STONE,12);
       if(care>.9f)growths(axis+Y*y,a,w,h);
       y+=h;
     }
   }
 }
 void crown(float spread,int ribs,float deep){
   for(int i=0;i<ribs;i++){
     float a=2*PI*(i+.5f)/ribs,w=some(1.6f,2.8f);
     V along=v(-sinf(a),0,cosf(a))*w;
     constexpr int steps=6;
     V last=spoke(a,r*.94f,top-deep);
     cut(STONE);
     for(int k=1;k<=steps;k++){
       float t=float(k)/steps,out=r*.94f+(spread-r*.94f)*t*t*(.55f+.45f*t);
       V p=spoke(a,out,top-deep*(1-t)),ip=spoke(a,r*.8f,p.y),il=spoke(a,r*.8f,last.y);
       m.quad(last-along,p-along,ip-along,il-along,CAVERN_MASS);
       m.quad(last+along,il+along,ip+along,p+along,CAVERN_MASS);
       m.quad(last-along,last+along,p+along,p-along,CAVERN_MASS);
       last=p;
     }
     if(chance(.7f))strut(spoke(a,mix(r,spread,.5f),top-.2f*deep),spoke(a+2*PI/ribs,mix(r,spread,.5f),top-.2f*deep),1.3f);
   }
   for(int k=0;k<4;k++){float t=(k+.6f)/4;ring(r*.8f,mix(r*1.02f,spread*.93f,t*t),top-deep*(1-t)*.9f,some(3,7),48,k%2?STEEL:STONE,.03f);}
 }
 void foot(float spread,float high){
   for(int k=0;k<4;k++){
     float t=k/4.f,out=mix(spread,r*1.03f,t),y=high*(.16f+.24f*k);
     Plan p{rgb(0),0,out,out,28};
     float lo=k?high*(.16f+.24f*(k-1)):-14;
     for(int i=0;i<28;i++){
       float width;
       Frame f=side(p,i,lo,width);
       if(k&&chance(.5f))facade(f,width,y-lo,d.choose(SKINS),some(0,1));
       else{slabOn(f,v(0,.5f*(y-lo),-.1f),v(width,y-lo,.2f),STONE);fittings(f,width,y-lo);}
     }
     deck(p,1.6f,y,2.2f,STONE);
   }
   int fins=14;
   for(int i=0;i<fins;i++){
     float a=2*PI*(i+.5f)/fins,w=some(1.7f,2.7f);
     if(fabsf(a-1.5f*PI)<.3f)continue;
     V along=v(-sinf(a),0,cosf(a))*w;
     V p=spoke(a,spread*1.16f,-14),q=spoke(a,spread*1.13f,high*.3f),t=spoke(a,r*1.01f,high*1.5f),b=spoke(a,r*.9f,-14);
     cut(STONE);
     for(int s:{-1,1}){m.quad(p+along*float(s),q+along*float(s),t+along*float(s),b+along*float(s),CAVERN_MASS);}
     m.quad(p-along,p+along,q+along,q-along,CAVERN_MASS);m.quad(q-along,q+along,t+along,t-along,CAVERN_MASS);
     if(chance(.5f))glowAt(q+Y*1.2f,1.2f,chance(.5f)?WARNING:BULB);
   }
 }
 void ducts(int count,float at){
   for(int i=0;i<count;i++){
     float a=some(0,2*PI),w=some(.7f,2.3f),lo=top*some(0,.5f),hi=top*some(.62f,1);
     conduit(spoke(a,at+w,lo),spoke(a,at+w,hi),w,some(12,21),8);
     int clamps=int((hi-lo)/some(24,40));
     for(int k=0;k<clamps;k++)strut(spoke(a,at-3,lo+(k+.5f)*(hi-lo)/clamps),spoke(a,at+2.2f*w,lo+(k+.5f)*(hi-lo)/clamps),.7f);
     if(lo>30&&chance(.7f)){V p=spoke(a,at+w,lo);conduit(p,p+spoke(a,some(3,9),-some(2,8)),w*.96f,7,8);}
   }
 }
 void cage(){
   constexpr int sides=11,levels=10;
   float base=.07f*top,storey=(.86f*top-base)/levels;
   auto knot=[&](int k,int level){
     float t=float(level)/levels,out=r*(.98f+.16f*(2*t-1)*(2*t-1));
     return spoke(2*PI*(k+.5f*(level%2))/sides,out,base+level*storey);
   };
   for(int n=0;n<levels;n++){
     float y=knot(0,n+1).y,out=hypotf(knot(0,n+1).x,knot(0,n+1).z);
     ring(.66f*r,out+1.2f,y,1.5f,33,n%2?STONE:STEEL,.05f);
     for(int k=0;k<sides;k++)for(int s:{0,1}){
       V a=knot(k,n),b=knot(k+s-(n+1)%2,n+1);
       if(chance(.07f)){V stop=mix(a,b,some(.2f,.5f));strut(a,stop,2.1f);strut(stop,stop-Y*some(6,15)+spoke(some(0,2*PI),4,0),1.3f);trail(stop,some(12,44),.2f);continue;}
       strut(a,b,2.1f,.3f,1);
       if(chance(.12f))trail(mix(a,b,some(.3f,.8f)),some(14,60),.17f);
     }
     for(int k=0;k<sides;k++){cut(STONE,.4f,1);m.box(knot(k,n+1)-Y*.7f,v(1.9f,2.3f,1.9f),CAVERN_MASS);}
     if(n%2)for(int k=0;k<sides;k+=2)if(chance(.4f))glowAt(knot(k,n+1)-Y*3.4f,.8f,WARNING);
   }
 }
 void bundled(){
   constexpr float signedShaft=.52f;
   bool caged=care>.9f;
   if(caged){shaftWall(.66f*r,14,20,top-40);cage();engaged(4,.68f*r,.13f*r);}
   else{shaftWall(.46f*r,10,20,top-40);engaged(6,.72f*r,.26f*r,signedShaft);}
   ducts(int(7*care)+2,(caged?.72f:.95f)*r);
   for(int k=0;k<5;k++)gallery(.92f*r,some(3.5f,7),top*(.2f+.15f*k)+some(-9,9),.16f);
   crown(1.75f*r,14,.17f*top);
   foot(1.3f*r,.08f*top);
 }
 void drums(){
   float y=-14;int i=0;
   while(y<top){
     float t=sat(y/top),waist=.72f+.46f*(2*t-1)*(2*t-1)+.05f*sinf(7*t);
     float h=fminf(top-y,some(34,66)),out=r*waist*(i%2?.9f:1);
     Plan p{rgb(0),.1f*i,out,out,16};
     if(i==3||i==7){
       stage({rgb(0),0,.4f*out,.4f*out,8},y,y+h,some(0,.4f),.6f);
       for(int k=0;k<13;k++){
         V foot=spoke(2*PI*k/13,.86f*out,y);
         if(chance(.16f)){strut(foot,foot+Y*some(.2f,.4f)*h+spoke(some(0,2*PI),4,0),2);trail(foot+Y*h,some(8,.6f*h),.3f);continue;}
         column(foot,foot+Y*h,2.6f,2.3f,STONE,8);column(foot+Y*(h-3),foot+Y*h,2.4f,4.6f,STONE,8);
       }
     }else stage(p,y,y+h,some(0,1),.42f);
     deck(p,some(2,5),y+h,some(2,4.4f),i%2?STEEL:STONE);
     if(chance(.7f))gallery(out,some(3,6),y+h*some(.3f,.7f),.2f);
     y+=h;i++;
   }
   ducts(int(5*care)+2,.9f*r);
   crown(1.7f*r,16,.15f*top);
 }
 void severed(){
   float low=.33f*top,high=.56f*top;
   shaftWall(.88f*r,18,-10,low);
   Plan p{rgb(0),0,.88f*r,.88f*r,18};
   for(int i=0;i<46;i++){
     float a=some(0,2*PI),out=r*some(.1f,.82f),h=some(4,34)*(1.1f-out/r*.5f);
     m.seed=keyed(chance(.7f)?STONE:STEEL,d());
     block(level(spoke(a,out,low),some(0,3)).tilted(X,some(-.18f,.18f)),v(0,.4f*h,0),v(some(3,10),h,some(2,7)),CAVERN_MASS);
   }
   shaftWall(.88f*r,18,high,top-30);
   torn(p,high,52);
   deck(p,0,high+1,1,HOLLOW);
   for(int i=0;i<6;i++){
     float a=some(0,2*PI);
     strut(spoke(a,r*.7f,high+4),spoke(a+some(-.3f,.3f),r*some(.7f,1.2f),high-some(24,70)),1.5f);
   }
   for(int i=0;i<4;i++){float a=PI*(.5f*i+.2f);truss(spoke(a,.98f*r,low-26),spoke(a+some(-.12f,.12f),.9f*r,high+22),5,5,int((high-low)/9),.7f);}
   crown(1.8f*r,14,.16f*top);
   foot(1.35f*r,.09f*top);
   ducts(4,.95f*r);
   for(int i=0;i<60;i++){
     float a=some(0,2*PI),out=r*some(1.1f,2.6f),h=some(4,17);
     m.seed=keyed(STONE,d());
     block(level(spoke(a,out,0),some(0,3)).tilted(X,some(-.7f,.7f)).tilted(Z,some(-.5f,.5f)),v(0,.2f*h,0),v(some(5,19),h,some(4,12)),CAVERN_MASS);
   }
 }
};
inline Mesh pillar(int kind,float r,float top,float detail){
 Mesh m;
 if(kind==0){Colossus(m,top).build();return m;}
 Pillar p(m,4411u+37u*kind,detail,r,top);
 switch(kind){
 case 1:p.bundled();break;
 case 2:p.drums();break;
 default:p.severed();
 }
 return m;
}
}
