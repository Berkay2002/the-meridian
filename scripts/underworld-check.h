#pragma once

namespace underworld {
inline void checkBoots(){
 int strikes=0;
 float slip=0,air=0,extension=0,elbow=0;
 contacts([&](float t,int id,int side,V heel){
   ++strikes;
   Beat b=patrol(id);
   require(fabsf(heel.y-deck)<.0001f,"Patrol footfall off deck");
   Mesh sample;
   Officer(sample,b,id,t).draw();
   float gap=1;
   for(size_t j=0;j<sample.vertices.size();j++)
     if(sample.faces[j/3].mat==PATROL_RUBBER)gap=fminf(gap,len(heel-sample.vertices[j]));
   require(gap<.0002f,"Patrol boot and heel cue disagree");
   V toe=heel+b.forward()*(.146f*b.height);
   for(int i=0;i<100;i++){
     float phase=i*.01f,time=t+phase*b.period;
     auto boot=bootAt(b,side,time);
     auto pose=Stance(b,id,time);
     V h=b.world(boot.at(0,0,-.043f),time),p=b.world(boot.at(0,0,.103f),time);
     if(phase<.6f)slip=fmaxf(slip,phase<.29f?len(h-heel):len(p-toe));
     air=fmaxf(air,fminf(h.y,p.y)-deck);
     require(fminf(h.y,p.y)>=deck-.0001f,"Patrol sole through floor");
     extension=fmaxf(extension,len(boot.ankle()-pose.hip(side)));
     V bend=pose.elbow(side,id);
     require(fabsf(len(bend-pose.shoulder(side))-.177f)<.00001f&&fabsf(len(bend-pose.wrist(side,id))-.164f)<.00001f,
             "Arm changed length with pose");
     elbow=fmaxf(elbow,len(pose.wrist(side,id)-pose.shoulder(side)));
   }
 });
 printf("%d patrol contacts, slip %.6f m, step height %.3f m, reach %.5f leg, %.5f arm\n",
        strikes,slip,air,extension,elbow);
 require(strikes>=56&&slip<.0001f&&air>.07f&&air<.126f,"Patrol stride or contact changed");
 require(extension<=.4931f&&elbow<=.3411f,"Patrol joints overextended");
}
struct Block{
 V lo,hi;
 Block(V a,V b,V c){
   lo=v(fminf(a.x,fminf(b.x,c.x)),fminf(a.y,fminf(b.y,c.y)),fminf(a.z,fminf(b.z,c.z)));
   hi=v(fmaxf(a.x,fmaxf(b.x,c.x)),fmaxf(a.y,fmaxf(b.y,c.y)),fmaxf(a.z,fmaxf(b.z,c.z)));
 }
 float distance2(V eye)const{
   V d=v(fmaxf(0,fmaxf(lo.x-eye.x,eye.x-hi.x)),fmaxf(0,fmaxf(lo.y-eye.y,eye.y-hi.y)),
         fmaxf(0,fmaxf(lo.z-eye.z,eye.z-hi.z)));
   return dot(d,d);
 }
};
inline void fixedRoute(){
 Mesh m;
 Shaft place{{m}};
 place.structure();
 size_t well=m.faces.size();
 place.build();
 std::vector<Block> boxes;
 for(size_t i=0;i<m.faces.size();i++){
   auto p=&m.vertices[i*3];
   require(fabsf(len(m.faces[i].normal)-1)<.01f,"Degenerate shaft face");
   boxes.emplace_back(p[0],p[1],p[2]);
 }
 float gap2=1.e6f,clearance2=1.e6f,cage2=1.e6f;
 float gapTime=0;
 for(int k=78*96;k<=105*96;k++){
   float t=k/96.f;
   V eye=view(t).o;
   if(eye.y>850||eye.z<-322||eye.z>16)continue;
   for(size_t i=0;i<boxes.size();i++){
     auto& b=boxes[i];
     if(b.lo.y>eye.y+6||b.hi.y<eye.y-6)continue;
     float distance=b.distance2(eye);
     if(i<well)gap2=fminf(gap2,distance);
     else if(distance<clearance2){
       clearance2=distance;
       gapTime=t;
     }
   }
   V p=freightCar(t),extent=v(4.32f,5.75f,4.14f);
   cage2=fminf(cage2,Block(p-extent,p,p+extent).distance2(eye));
   require(p.y-extent.y>shaftLow+5&&p.y+extent.y<railTop,"Car hit hoist works");
 }
 printf("Freight passage clearance %.3f m, cage %.3f m, patrol deck %.3f m at %.3f s\n",
        sqrtf(gap2),sqrtf(cage2),sqrtf(clearance2),gapTime);
 require(gap2>16&&cage2>100&&clearance2>6.25f,"Camera too close to the underworld structure");
}
inline void checkDress(){
 float largest=0,smallest=1,sight=1;
 for(int k=2056;k<=2104;k++)for(int id:{0,1}){
   float t=k/24.f;
   Mesh m;
   auto b=patrol(id);
   Officer officer(m,b,id,t);
   auto& pose=officer.pose;
   float width=0;
   for(int s:{-1,1}){
     size_t begin=m.vertices.size();
     officer.arm(s);
     V joint=officer.world(pose.shoulder(s));
     V side=officer.rotate(pose.right)*float(s);
     V centre=officer.world(pose.chest);
     float reach=0;
     for(size_t j=begin;j<m.vertices.size();j++){
       V p=m.vertices[j];
       if(fabsf(p.y-joint.y)>.034f*b.height)continue;
       reach=fmaxf(reach,dot(p-centre,side)/b.height);
     }
     width+=reach;
   }
   largest=fmaxf(largest,width);
   smallest=fminf(smallest,width);
   size_t start=m.vertices.size();
   officer.helmet();
   V gaze=officer.rotate(pose.sightLine()),head=officer.rotate(pose.headTop());
   V across=cross(head,gaze),origin=officer.world(pose.visor());
   float rim=1;
   for(size_t j=start;j<m.vertices.size();j++){
     U mat=m.faces[j/3].mat;
     if(!onPatrol(mat))continue;
     V d=(m.vertices[j]-origin)/b.height;
     if(dot(gaze,d)<.049f||fabsf(dot(across,d))>.028f)continue;
     float y=dot(head,d);
     if(y>0)rim=fminf(rim,y);
   }
   require(rim<.044f,"Helmet missing brow");
   sight=fminf(sight,rim);
 }
 printf("Patrol shoulder span %.4f to %.4f, brow %.4f in units of stature\n",smallest,largest,sight);
 require(smallest>.263f&&largest<.31f,"Check shoulder fit");
 require(sight>.019f,"Helmet casts too far over eyes");
}
inline void watchPatrol(){
 float peak=0,away=0,previousX=0,previousY=0;
 int run=0,held=0;
 Beat b=patrol(0);
 for(int frame=2056;frame<=2104;frame++){
   float t=(frame+.21f)/24;
   Cam cam=view(t);
   Stance a(b,0,t);
   V eye=b.world(a.visor(),t)-cam.o;
   V g=a.sightLine();
   V direction=b.across()*g.x+Y*g.y+b.forward()*g.z;
   float error=acosf(sat(dot(-unit(eye),direction)))*180/PI;
   auto screen=[&](V axis){return dot(eye,axis)/(dot(axis,axis)*dot(cam.f,eye));};
   float x=960*screen(cam.r),y=540*screen(cam.u);
   float speed=hypotf(x-previousX,y-previousY);
   if(frame<=2062)away=fmaxf(away,error);
   if(frame>=2062&&frame<=2087){
     peak=fmaxf(peak,speed);
     run=error<5&&speed<16&&fabsf(x)<880&&fabsf(y)<440?run+1:0;
     held=std::max(held,run);
   }
   previousX=x;
   previousY=y;
 }
 printf("Patrol glance %.1f degrees away, %d steady frames, up to %.2f pixels per frame\n",away,held,peak);
 require(away>=35&&held>=12,"Patrol look lost in the turn");
}
inline void movingRoute(){
 auto meshAt=[](float t){
   Mesh m;
   Shaft place{{m}};
   place.cage(t);
   place.doors(t);
   place.people(t);
   return m;
 };
 float track=0,feet=0;
 int together=0,close=0;
 auto reference=meshAt(87);
 for(int k=79*24;k<=91*24;k++){
   float t=k/24.f;
   Mesh a=meshAt(t),b=meshAt(t+1.f/48);
   require(a.portraits.size()==2&&b.portraits.size()==2,"Patrol lost a face");
   for(size_t j=0;j<a.portraits.size();j++)
     require(a.portraits[j].identity==b.portraits[j].identity&&a.portraits[j].identity==reference.portraits[j].identity,
             "Patrol identity changed during shutter");
   require(a.faces.size()==reference.faces.size()&&a.faces.size()==b.faces.size()
      &&a.smoothing.size()==b.smoothing.size(),"Changing freight topology");
   for(size_t j=0;j<a.faces.size();j++){
     Face f=a.faces[j],g=b.faces[j];
     require(f.mat==g.mat&&f.seed==g.seed&&f.smooth==g.smooth,"Unstable lift or patrol face");
     require(std::isfinite(f.normal.x+f.normal.y+f.normal.z+g.normal.x+g.normal.y+g.normal.z),
             "Invalid moving normal");
   }
   for(size_t j=0;j<a.vertices.size();j++){
     V p=a.vertices[j],q=b.vertices[j];
     require(std::isfinite(p.x+p.y+p.z+q.x+q.y+q.z),"Invalid moving vertex");
     if(onPatrol(a.faces[j/3].mat)&&p.y<12.f){
       require(p.y>deck-.001f&&p.x<lip-.263f&&p.z>=first&&p.z<last,"Officer off patrol deck");
       feet=fmaxf(feet,len(p-q));
     }else track=fmaxf(track,len(p-q));
   }
   if(k<2055||k>2100)continue;
   Cam cam=view(t);
   float metrics[2]={},centre[2]={};
   for(int id:{0,1}){
     Beat beat=patrol(id);
     Stance stance(beat,id,t);
     V head=beat.world(stance.neck+Y*.116f,t)-cam.o,foot=beat.world(rgb(0),t)-cam.o;
     auto pixel=[](V point,V axis,V forward){return dot(point,axis)/(dot(axis,axis)*dot(point,forward));};
     float high=pixel(head,cam.u,cam.f);
     centre[id]=pixel(head,cam.r,cam.f);
     if(dot(head,cam.f)>0&&fabsf(centre[id])<.95f&&fabsf(high)<.91f)
       metrics[id]=540*(high-pixel(foot,cam.u,cam.f));
   }
   if(fabsf(centre[0]-centre[1])>.04f){
     float height=fminf(metrics[0],metrics[1]);
     together+=height>=95;
     close+=height>=173;
   }
 }
 auto again=meshAt(87);
 require(!memcmp(reference.vertices.data(),again.vertices.data(),reference.vertices.size()*sizeof(V)),
         "Patrol changed on restart");
 printf("Underworld shutter travel %.4f m, patrol %.4f m. Pair readable %d frames, close %d\n",
        track,feet,together,close);
 require(together>=42&&close>=25,"Patrol staging too short");
 require(track<=1.038f&&feet<.159f,"Sudden patrol or freight motion");
 require(gateOpen(86)==0&&gateOpen(87.11f)==1&&gateOpen(92)==0,"Gate clock changed");
}
inline float riderError(const BarrowPose& ride,const Porter& driver,float t){
 constexpr float h=1.f/16;
 V start=barrowAt(t-h).base,finish=barrowAt(t+h).base;
 V acceleration=((finish-ride.base)+(start-ride.base))/(h*h);
 V support=unit(acceleration+Y*9.81f);
 V balance=unit(ride.direction(driver.eyes()));
 return acosf(sat(dot(support,balance)))*180/PI;
}
inline V deckExtent(const BarrowPose& ride){
 auto extent=[](V a){return v(fabsf(a.x),fabsf(a.y),fabsf(a.z));};
 return extent(ride.right)*.746f+extent(ride.axis)*1.4f+extent(ride.up)*1.175f;
}
inline void checkBarrow(){
 Mesh site;
 Shaft works{{site}};
 works.build();
 works.structure();
 bazaar(site);
 regulators(site,0,true);
 std::vector<Block> walls;
 for(size_t j=0;j<site.vertices.size();j+=3){
   Block b(site.vertices[j],site.vertices[j+1],site.vertices[j+2]);
   if(b.lo.x<0&&b.hi.x>-20&&b.lo.y<10&&b.hi.y>2&&b.hi.z>-87&&b.lo.z<-16)walls.push_back(b);
 }
 auto pose=[](float t){Mesh m;deliver(m,t);return m;};
 Mesh count=pose(88);
 require(count.portraits.size()==1,"Porter missing a face");
 float clearance=1.e6f,lens=1.e6f,travel=0,grip=0,tilt=0,deviation=0,leg=0;
 int run=0,best=0;
 V nearPoint{};
 float nearTime=0;
 for(int k=85*96;k<=100*96;k++){
   float t=k/96.f;
   auto ride=barrowAt(t);
   Cam cam=view(t);
   V centre=ride.point(v(0,.61f,.07f));
   lens=fminf(lens,len(centre-cam.o));
   Mesh scratch;
   Porter driver(scratch,ride,t);
   V extent=deckExtent(ride);
   require(fabsf(1-dot(ride.right,cross(ride.up,ride.axis)))<.00001f,"Handcart lost its axes");
   float error=riderError(ride,driver,t);
   require(std::isfinite(error),"No rider balance");
   deviation=fmaxf(deviation,error);
   tilt=fmaxf(tilt,acosf(sat(ride.up.y))*180/PI);
   V middle=ride.point(v(0,.688f,.066f));
   for(auto& wall:walls){
     V delta=v(fmaxf(0,fmaxf(wall.lo.x-middle.x,middle.x-wall.hi.x)-extent.x),
               fmaxf(0,fmaxf(wall.lo.y-middle.y,middle.y-wall.hi.y)-extent.y),
               fmaxf(0,fmaxf(wall.lo.z-middle.z,middle.z-wall.hi.z)-extent.z));
     if(len(delta)<clearance){
       clearance=len(delta);
       nearTime=t;
       nearPoint=(wall.lo+wall.hi)*.5f;
     }
   }
   if(k%4)continue;
   V shoe=ride.point(Z*stepBoard);
   V head=ride.point(driver.world(driver.eyes()));
   V figure=head-cam.o;
   auto project=[&](V axis,V p){return dot(p,axis)/(dot(axis,axis)*dot(cam.f,p));};
   float x=960*project(cam.r,figure),y=540*project(cam.u,figure);
   float h=y-540*project(cam.u,shoe-cam.o);
   run=(t>87.5f&&dot(figure,cam.f)>0&&fabsf(x)<807&&fabsf(y)<398&&h>94)?run+1:0;
   best=std::max(best,run);
   Mesh a=pose(t),b=pose(t+1.f/48);
   require(a.faces.size()==count.faces.size()&&a.faces.size()==b.faces.size()
      &&a.smoothing.size()==b.smoothing.size(),"Changing cart topology");
   for(size_t j=0;j<a.faces.size();j++){
     Face f=a.faces[j],g=b.faces[j];
     require(f.mat==g.mat&&f.seed==g.seed&&f.smooth==g.smooth,"Unstable barrow face");
   }
   require(a.portraits.size()==1&&len(a.portraits[0].head.o-head)<.0001f,"Porter head left the turning deck");
   Cam portrait=a.portraits[0].head;
   require(fabsf(dot(portrait.f,cross(portrait.r,portrait.u))-1)<.00001f,"Porter face frame invalid");
   float sole[]={1,1};
   for(size_t j=0;j<a.vertices.size();j++){
     V p=a.vertices[j],q=b.vertices[j],d=ride.local(p);
     if(a.faces[j/3].mat==BOOT&&d.z<-.21f&&d.z>-1.02f){
       int foot=int(d.x>0);
       sole[foot]=fminf(sole[foot],d.y);
     }
     require(fabsf(d.x)<.746f&&d.y>-.487f&&d.y<1.863f&&d.z>-1.334f&&d.z<1.466f,
             "Porter outside cart envelope");
     travel=fmaxf(travel,len(p-q));
   }
   for(int s:{-1,1}){
     require(fabsf(sole[int(s>0)])<.00004f,"Boot separated from deck");
     leg=fmaxf(leg,len(driver.hip(s)-driver.ankle(s)));
     V shoulder=driver.upper(s);
     V wrist=driver.grip(s)+v(.004f*s,.007f,-.031f);
     grip=fmaxf(grip,len(shoulder-wrist));
   }
 }
 printf("Handcart %.3f m scenery at %.2f (%.1f %.1f %.1f), %.3f m lens, %d readable frames, %.3f motion, %.3f reach\n",
       clearance,nearTime,nearPoint.x,nearPoint.y,nearPoint.z,lens,best,travel,grip);
 require(clearance>.03f&&lens>6&&best>=22,"Check porter route");
 printf("Handcart tilt %.2f degrees, maximum balance error %.2f degrees, leg extension %.4f\n",tilt,deviation,leg);
 require(tilt>17&&tilt<28&&deviation<10,"Check turn and rider balance");
 require(travel<.225f&&grip<.316f&&leg<.502f,"Check porter shutter and grips");
}
inline void check(){
 checkBarrow();
 checkBoots();
 checkDress();
 watchPatrol();
 fixedRoute();
 movingRoute();
}
}
