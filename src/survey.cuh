#pragma once
#include "survey.h"
#include "cloud.h"
#include "spur.cuh"

D V regionalLight(V p,V q,V n,V up,V d,U material,float seed,float footprint,float sunlit){
 float altitude=len(p+v(0,R,0))-R;
 float incidence=dot(up,P.sun);
 float day=ease(-.019f,.072f,incidence);
 float hot=ease(.03f,.42f,incidence);
 float roof=ease(.33f,.92f,fabsf(dot(up,n)));
 bool arterial=material==TRACKBED||material==RAILWAY||material==TRANSFORMER;
 bool ground=material==CITY;
 float age=noise(q*.0000084f+v(71,32,14));
 float smog=noise(q*.000022f+v(2,59,11));
 float precinct=noise(q*.000038f+v(11,46,87));
 float area=noise(q*.000056f+v(47,15,93));
 float grain=sat(.49f*age+.33f*smog+.18f*area);
 float power=.69f*noise(q*.000043f+v(26,42,19))+.31f*hash2(.00037f*q.x,.00039f*q.z);
 float circuit=ease(-.035f,.055f,-incidence+.092f*(power-.43f));
 float evening=ease(.067f,.002f,incidence);
 power::Supply supply{};
 if(evening>0){
   supply=power::network(q,incidence,power);
   circuit=mix(circuit,.18f*circuit+.72f*supply.homes+.1f*supply.depot,evening);
 }
 float worksId=hash2(q.x*.0000686f+.211f,q.z*.0000525f+.617f);
 auto district=survey::precinct(q.x,q.z);
 float civic=ease(860000,461000,sqrtf(p.x*p.x+p.z*p.z));
 float high=ease(.32f,.92f,mix(worksId,district.material,.53f*civic));
 float pitch=590+1370*high;
 float a=q.x/pitch+.13f*seed,w=q.z/(pitch*1.48f);
 float zone=hash2(a,w);
 float u=fract(a),z=fract(w);
 float edge=fminf(fminf(u,1-u),fminf(z,1-z));
 float pixels=footprint/pitch;
 float visible=ease(.71f,.052f,pixels);
 float trim=ease(.14f,.02f,pixels);
 float panel=ease(.04f,.092f,edge);
 float plant=hash2(u*5,w*7);
 float ledge=line(z+.401f,.042f)*ease(.13f,.21f,fminf(u,1-u));
 float hatch=ease(.18f,.32f,u)*ease(.77f,.56f,u)*ease(.47f,.6f,z)*ease(.88f,.76f,z);
 float rib=line(z*11,.373f);
 float service=panel*ease(.62f,.76f,plant);
 float shade=1+visible*((zone-.49f)*.21f-.42f*(1-panel)+.53f*ledge-.48f*hatch)
              +trim*service*((rib-.59f)*.63f-.24f);
 float curb=ease(-180-footprint,350+footprint,district.setback);
 float darker=ease(1150,80,footprint);
 float reserve=ease(0,720+footprint,survey::freightClear(q));
 float cut=mix(1.f,.56f+.44f*curb,civic*darker);
 float mark=.27f*visible*ledge+.72f*service*trim;
 float tone=ground?.053f+.18f*zone:seed;
 float yard=hash2(q.x*.000218f+.16f,q.z*.000371f+.84f);
 float weight=sat(.34f*grain+.69f*tone+.34f*(precinct-.51f)
                 +.33f*(worksId-.516f)+.30f*(yard-.5f));
 float family=.58f*district.material+.28f*district.volume+.14f*yard;
 float rank=.53f*tone+.47f*family;
 weight=mix(weight,rank,civic*.75f);
 float pale=ease(.343f,.875f,weight);
 V ceramic=mix(v(.073f,.083f,.093f),v(.411f,.387f,.346f),pale);
 V alloy=mix(v(.032f,.046f,.059f),v(.271f,.291f,.291f),weight);
 float works=material==WAREHOUSE?.78f:material==EXCHANGE?.49f:.11f;
 V metal=mix(ceramic,alloy,works);
 float alloyTown=ease(.35f,.86f,district.seed);
 V weather=mix(v(.835f,.96f,1.08f),v(1.11f,1.f,.843f),alloyTown);
 metal=metal*mix(rgb(1),weather,.68f*civic)*(.73f+.23f*curb);
 metal=metal*mix(.58f,1.f,reserve);
 float upper=ease(860,1920,altitude);
 V glass=metal*v(.702f,.814f,.893f);
 float tower=upper*ease(.029f,.67f,day)*civic;
 metal=mix(metal,glass,tower*(1-.41f*roof));
 if(ground)metal=mix(v(.021f,.034f,.046f),v(.11f,.141f,.171f),zone);
 if(arterial){
   float signal=hash2(floorf(q.z*.0037f),floorf(q.x*.0057f));
   float longitudinal=ease(.19f,.43f,signal);
   if(material==TRACKBED)metal=v(.016f,.025f,.034f)*(.46f+.32f*signal);
   if(material==RAILWAY)metal=mix(v(.031f,.048f,.071f),v(.086f,.15f,.201f),longitudinal);
   if(material==TRANSFORMER)metal=mix(v(.072f,.061f,.047f),v(.16f,.108f,.062f),signal);
 }
 V skyLight=mix(v(.056f,.076f,.115f),v(.257f,.318f,.385f),day);
 float blueHour=evening*ease(-.21f,-.01f,incidence)*ease(760,210,footprint);
 skyLight=skyLight*(1+2.7f*blueHour);
 V amber=mix(v(2.07f,.563f,.176f),v(1.51f,1.38f,1.21f),hot);
 float cavity=ground?.41f:mix(.49f,.95f,roof)*(.86f+.14f*ease(0,970,altitude));
 float direct=.23f*roof+sat(dot(n,P.sun))*1.56f;
 float scatter=mix(1.f,.784f,civic*day*ease(420,74,footprint));
 V colour=metal*shade*(skyLight*cavity+amber*(sunlit*day*direct*scatter));
 colour=colour+skyLight*(tower*(1-sunlit)*(.024f+.082f*roof));
 if(!arterial)colour=colour*cut;
 float metalGlint=ease(.96f,.994f,dot(unit(P.sun-d),n));
 colour=colour+amber*(sunlit*day*.23f*metalGlint*ease(.72f,.96f,zone));
 float lampField=hash2(a*13,w*11);
 float light=visible*ease(.77f,.97f,lampField);
 V orange=v(1,.441f,.131f),cool=v(.52f,.791f,1.f);
 V tint=mix(orange,cool,ease(.49f,.815f,age+.31f*(area-.5f)+.23f*(smog-.5f)));
 float grid=ground?.029f:(.76f*mark+.39f*light+.11f*zone)*(.29f+.88f*seed);
 float dusk=.093f+1.6f*circuit;
 float city=ease(.34f,.69f,grain+.31f*precinct-.145f);
 float ribbons=line(q.z*.000143f+.48f*smog,.075f)*ease(.51f,.68f,area);
 ribbons+=line(q.x*.000118f+.84f*precinct,.052f)*ease(.42f,.79f,smog);
 ribbons*=ease(.39f,.68f,noise(q*.000139f+v(27,6,9)));
 float spine=expf(-.000197f*fmaxf(0,survey::corridor(q)));
 float windows=ease(.57f,.76f,noise(q*.00049f+v(3,14,55)));
 float activity=.94f*grid+.27f*ribbons+.219f*windows+.048f*spine;
 if(evening>0){
   float hall=.33f*worksId+.37f*yard+.30f*age;
   float occupied=ease(.451f,.61f,hall);
   float ridge=expf(-.00068f*fmaxf(0,survey::corridor(q)));
   float close=ease(970,36,footprint);
   float s=close*(.39f+.73f*occupied);
   float decklights=.68f*grid+.141f*ribbons+.085f*windows+.044f*spine+.037f*ridge;
   activity=mix(activity,decklights*(.24f+.83f*s),evening);
   float precincts=ease(.34f,.78f,.51f*grain+.49f*power);
   V glow=nightWorks(supply,footprint,city,.41f*area+.32f*seed+.27f*power);
   const V route=routeMap(p);
   float x=route.x,z=route.z;
   V longRoutes=interchange(x,z,312000,footprint,.31f+.38f*age)+
        interchange(.83f*x-.56f*z,.56f*x+.83f*z,90300,footprint,.28f+.47f*smog)*.81f;
   V local=interchange(q.x,q.z,27600,footprint,.11f+.69f*grain);
   float passenger=.27f+.73f*supply.depot;
   float group=.17f+1.23f*ease(.24f,.78f,.69f*power+.31f*area);
   float road=(longRoutes.x*.69f+.11f*longRoutes.z)*(.39f+.61f*power)
             +(.37f*local.x+.15f*local.z)*group;
   float node=(.31f*longRoutes.y+.47f*local.y)*(.24f+.61f*power);
   V traffic=mix(tint,v(1,.67f,.315f),.47f)*(road*group)
        +mix(tint,v(.741f,.842f,1.16f),.47f)*node;
   float lift=ease(12000,55000,P.a.o.y);
   V halls=glow*((1.17f+1.37f*precincts)*mix(1.32f-.98f*roof,.58f+.42f*roof,ease(150000,420000,P.a.o.y)));
   colour=colour+(halls+traffic*(passenger*lift))*evening;
 }
 V facade=ground?rgb(0):facadeGlow(p,up,altitude,roof,footprint,P.a.o.y);
 colour=colour+facade;
 float foot=3.1f*expf(-.0021f*fmaxf(0,altitude));
 activity*=mix(1.f,ground?2.4f:mix(foot,.34f,roof),blueHour);
 float clustered=ground?0:blueHour*ease(118,52,footprint);
 activity*=mix(1.f,.21f+2.7f*ease(.52f,.81f,noise(p*.0088f)),clustered);
 tint=mix(tint,v(1,.6f,.29f),.8f*clustered);
 colour=colour+tint*(dusk*activity*(.051f+1.31f*city)*(.44f+.96f*power));
 if(arterial){
    float stations=ease(.57f,.87f,hash2(a*6,w*7));
    float lamps=material==RAILWAY?.39f:material==TRANSFORMER?1.37f:.031f;
    float group=hash2(.00033f*q.x+.71f,.00034f*q.z+.19f);
    float segment=.09f+.91f*ease(.315f,.78f,group);
    float rhythm=material==RAILWAY?.19f+.81f*segment:segment;
    colour=colour+(material==RAILWAY?cool:orange)*(lamps*(.127f+stations)*(.32f+circuit)*mix(rhythm,1.f,evening));
 }
 if(material>=SPUR_RECESS&&material<=SPUR_BEACON)
    colour=spurLight(q,n,up,d,material,seed,footprint,sunlit,circuit,day,amber,skyLight)+facade;
 float remote=ease(119,870,footprint);
 if(remote>0)colour=mix(colour,cutMap(p,footprint,colour,sat(incidence)),.59f*remote);
 float fixtures=material==RAILWAY||material==TRANSFORMER||material==EXCHANGE?.72f*roof:0.f;
 float platform=mix(fixtures,1.f,remote);
 if(platform>0){
    float shimmer=.66f+.34f*ease(.24f,.77f,hash2(q.x*.00081f,q.z*.00093f));
    colour=colour+survey::terminalLights(q,footprint)*((.41f+.74f*circuit)*shimmer*platform);
 }
 return colour+v(.011f,.017f,.026f)*day+v(.057f,.148f,.27f)*(day*powf(1-sat(-dot(up,d)),4.f));
}
