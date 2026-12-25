#pragma once
#include "officer.h"

namespace underworld {
struct Checkpoint {
 Mesh& m;
 void box(V p,float w,float h,float depth,U material){m.box(p,v(w,h,depth),material);}
 void pipe(V a,V b,float r,U material,int n=9){m.tube(a,b,r,r,material,n);}
 void lamp(V p,V size,float tint){
   float saved=m.seed;
   m.seed=tint;
   m.box(p,size,FREIGHT_LIGHT);
   m.seed=saved;
 }
 void foundations(){
   float length=last-first,width=lip-back;
   V mid=v((back+lip)*.5f,deck,(last+first)*.5f);
   m.seed=.4f;
   box(mid-Y*.381f,width,.394f,length,FREIGHT_JOIST);
   for(int j=0;j<13;j++){
     float z=first+2*j+1;
     for(int k=0;k<4;k++){
       m.seed=rnd(j*853+k+15004);
       V p=v(back+(k+.5f)*width*.25f,deck-.094f,z);
       box(p,width*.25f-.012f,.188f,1.987f,FREIGHT_FLOOR);
       for(int s:{-1,1}){
         m.drum(p+v(.908f*s,.094f,.88f),.003f,.023f,.021f,PATROL_ALLOY,7);
       }
     }
     box(v(lip-.27f,deck+.001f,z),.154f,.002f,1.954f,FREIGHT_YELLOW);
     box(v(lip-.535f,deck+.001f,z),.034f,.002f,1.977f,PATROL_TAPE);
     for(int k=0;k<7;k++){
       V p=v(lip-.726f,deck+.002f,z-.87f+.29f*k);
       box(p,.143f,.004f,.059f,PATROL_RUBBER);
     }
     V q=v(lip-.06f,deck-.285f,z);
     box(q,.15f,.52f,1.973f,FREIGHT_GATE);
     box(q+v(.04f,-.04f,0),.193f,.248f,1.497f,LOUVRE);
     if(j%3==0)lamp(q+v(.143f,.178f,0),v(.032f,.037f,1.03f),.31f);
   }
   for(float x:{lip-.135f,-14.53f,back+.27f}){
     box(v(x,deck-.54f,mid.z),.324f,.33f,length,FREIGHT_JOIST);
     pipe(v(x+.13f,deck-.655f,first),v(x+.13f,deck-.655f,last),.08f,OXIDE);
   }
   for(int i=0;i<5;i++){
     float z=first+.31f+6.34f*i;
     V q=v(back,deck-.46f,z);
     box(q+X*(width*.5f),width,.425f,.453f,FREIGHT_GATE);
     m.beam(q+X*5.7f,q-X*2.35f-Y*3.82f,.353f,FREIGHT_JOIST);
     box(q-X*2.31f-Y*3.72f,.81f,.82f,.9f,FREIGHT_WALL);
     for(int s:{-1,1}){
       box(q+X*5.72f+Z*(s*.236f),.55f,.49f,.048f,FREIGHT_JOIST);
     }
   }
   float x=lip-.103f;
   for(int j=0;j<=10;j++){
     V p=v(x,deck,mix(first+.072f,last-.072f,j*.1f));
     m.seed=.33f+rnd(j+737)*.19f;
     box(p+Y*.046f,.159f,.092f,.216f,FREIGHT_GATE);
     pipe(p,p+Y*1.046f,.032f,FREIGHT_JOIST,10);
     for(float y:{.212f,.518f,.984f})m.drum(p+Y*y,.067f,.051f,.049f,PATROL_ALLOY,9);
     if(j==0||j==10){
       box(p-X*(.5f*(x-back))+Y*.52f,x-back,1.04f,.093f,FREIGHT_GATE);
       pipe(p+Y*1.046f,p+Y*1.046f-X*(x-back),.038f,HANDRAIL);
     }
   }
   for(float y:{.25f,.56f,1.046f}){
     pipe(v(x,deck+y,first+.063f),v(x,deck+y,last-.063f),y>1?.034f:.012f,y>1?HANDRAIL:FREIGHT_JOIST,12);
   }
 }
 void vestibule(V o){
   V rear=o-X*2.83f;
   box(rear+Y*1.468f,.138f,2.966f,3.54f,FREIGHT_JOIST);
   box(o+v(-1.631f,2.886f,0),2.477f,.144f,3.457f,FREIGHT_WALL);
   for(int s:{-1,1}){
     float sign=float(s);
     V wall=o+Z*(sign*1.663f);
     box(wall+v(-1.627f,1.421f,0),2.443f,2.842f,.129f,FREIGHT_WALL);
     box(wall+v(-1.603f,.32f,-.076f*sign),2.42f,.535f,.036f,FREIGHT_GATE);
     for(float y:{.69f,2.21f}){
       box(wall+v(-1.6f,y,-.132f*sign),2.39f,.104f,.142f,FREIGHT_JOIST);
     }
     box(wall+v(-1.71f,1.39f,-.14f*sign),1.812f,1.182f,.165f,FREIGHT_GATE);
     lamp(wall+v(-1.71f,1.467f,-.238f*sign),v(1.686f,.762f,.041f),cabinLens);
     V route=wall+v(-1.714f,2.035f,-.241f*sign);
     box(route,1.694f,.273f,.086f,PATROL_RUBBER);
     for(int level=0;level<9;level++){
       V centre=route+v(.174f*(level-4),0,-.061f*sign);
       lamp(centre,v(.101f,.081f,.041f),level==3?.58f:.366f);
       if(level==3)lamp(centre-Y*.066f,v(.11f,.018f,.035f),.58f);
     }
     for(int i=-2;i<=2;i++)
       box(wall+v(-1.71f+i*.284f,1.474f,-.264f*sign),.029f,.793f,.048f,FREIGHT_JOIST);
     V rail=wall+v(-.544f,.92f,-.353f*sign);
     pipe(rail,rail-X*2.159f,.034f,BRONZE);
     for(int j=0;j<3;j++){
       V p=rail-X*(.182f+.895f*j);
       pipe(p,p+Z*(.224f*sign),.024f,PATROL_ALLOY);
     }
     V panel=rear+v(.122f,1.41f,.672f*sign);
     box(panel,.09f,2.672f,1.326f,FREIGHT_GATE);
     box(panel+X*.069f,.068f,1.616f,1.064f,FREIGHT_JOIST);
     for(int j=-4;j<=4;j++)box(panel+v(.13f,.15f*j,0),.052f,.113f,.97f,FREIGHT_WALL);
     lamp(panel+v(.06f,.94f,0),v(.031f,.033f,.936f),.61f);
     V edge=panel+v(.136f,.043f,.593f*sign);
     box(edge,.111f,2.39f,.128f,FREIGHT_JOIST);
     lamp(edge+X*.069f,v(.044f,2.137f,.074f),.184f);
   }
   V beam=cabinLight()+Y*.144f;
   box(beam,1.383f,.143f,2.723f,FREIGHT_JOIST);
   for(float dz:{-.91f,0.f,.91f})lamp(beam+v(0,-.091f,dz),v(1.179f,.058f,.173f),.342f);
   for(int j=0;j<6;j++){
     V slat=o+v(-.653f-.364f*j,.014f,0);
     box(slat,.349f,.027f,2.773f,FREIGHT_GATE);
     for(int s:{-1,1})box(slat+v(0,.015f,1.162f*s),.335f,.004f,.061f,FREIGHT_YELLOW);
   }
 }
 void arch(){
   V o=v(gateX,deck,gateZ);
   for(int s:{-1,1}){
     V base=o+Z*(1.93f*s);
     box(base+Y*1.65f,.73f,3.3f,.61f,FREIGHT_WALL);
     box(base+Y*.263f,.83f,.526f,.777f,FREIGHT_YELLOW);
     box(base+Y*1.847f+X*.418f,.159f,2.673f,.234f,FREIGHT_JOIST);
     V bulb=archLight(s);
     box(bulb-X*.032f,.281f,2.053f,.226f,FREIGHT_JOIST);
     lamp(bulb+X*.103f,v(.128f,1.97f,.11f),.129f);
     for(int k=0;k<7;k++){
       V p=base+Y*(.64f+.37f*k);
       pipe(p+X*.47f,p+X*.51f,.044f,PATROL_ALLOY,6);
     }
     V eye=base+X*.551f+Y*1.291f;
     box(eye,.19f,.44f,.241f,PATROL_SHELL);
     box(eye+X*.103f,.029f,.26f,.212f,PATROL_VISOR);
     lamp(eye+X*.125f+Y*.148f,v(.022f,.049f,.145f),.61f);
   }
   box(o+Y*3.231f,.923f,.856f,4.633f,FREIGHT_GATE);
   box(o+v(.496f,3.193f,0),.076f,.534f,2.813f,FREIGHT_NUMBER);
   vestibule(o);
   box(o+v(.059f,.027f,0),.59f,.054f,3.41f,FREIGHT_JOIST);
   for(int j=0;j<7;j++){
     V h=o+v(.421f,.022f,j*.336f-.997f);
     box(h,.336f,.044f,.19f,FREIGHT_YELLOW);
   }
 }
 void doors(float t){
   for(int s:{-1,1}){
     V p=doorLeaf(s,t);
     m.seed=s<0?.65f:.212f;
     box(p,.201f,2.764f,1.587f,FREIGHT_GATE);
     box(p+X*.112f+Y*.263f,.047f,1.08f,1.197f,FREIGHT_JOIST);
     lamp(p+X*.146f+Y*.263f,v(.028f,.916f,1.047f),.04f);
     for(int k=-1;k<=1;k++)box(p+v(.171f,.269f,k*.289f),.026f,.94f,.023f,FREIGHT_JOIST);
     box(p+X*.142f-Y*.487f,.103f,.241f,1.42f,FREIGHT_YELLOW);
     box(p-Z*(s*.754f)+X*.148f,.087f,2.713f,.077f,PATROL_RUBBER);
     for(int k=-3;k<=3;k++)box(p+v(.137f,-.916f,.171f*k),.105f,.425f,.048f,FREIGHT_JOIST);
   }
 }
 void ticketDesk(V ticket){
   V counter=ticket+v(0,-1.567f,-.271f);
   box(counter,3.864f,.097f,.47f,FREIGHT_GATE);
   box(counter+v(0,.051f,-.114f),3.81f,.013f,.214f,PATROL_ALLOY);
   for(int s:{-1,1}){
     V base=counter+v(s*1.267f,.054f,-.088f);
     box(base+Y*.181f,.074f,.362f,.056f,FREIGHT_JOIST);
     V screen=base+Y*.353f;
     box(screen,.536f,.352f,.11f,FREIGHT_GATE);
     box(screen-Z*.058f,.486f,.282f,.029f,PATROL_VISOR);
     for(int j=0;j<4;j++){
       float width=.143f+.18f*rnd(2300+s*27+j);
       lamp(screen+v(width*.5f-.209f,.093f-.061f*j,-.076f),v(width,.015f,.009f),j?.61f:.341f);
     }
     box(base+v(0,.041f,-.026f),.432f,.091f,.213f,FREIGHT_WALL);
     for(int j=0;j<5;j++)box(base+v(.064f*j-.127f,.09f,-.049f),.044f,.017f,.065f,PATROL_ALLOY);
   }
   V hatch=counter+v(0,.069f,.068f);
   box(hatch,.89f,.093f,.224f,FREIGHT_JOIST);
   for(int s:{-1,1})box(hatch+v(.416f*s,.201f,-.024f),.047f,.391f,.107f,FREIGHT_JOIST);
   box(hatch+v(0,.397f,-.019f),.877f,.06f,.149f,FREIGHT_JOIST);
   box(hatch+v(0,.228f,.032f),.789f,.327f,.037f,PATROL_VISOR);
   for(int j=0;j<4;j++)box(ticket+v(0,-.084f-.062f*j,-.249f),3.61f,.031f,.124f,FREIGHT_GATE);
   V press=counter+v(-.617f,.057f,-.071f);
   box(press+Y*.063f,.231f,.126f,.217f,FREIGHT_YELLOW);
   box(press+Y*.139f,.171f,.031f,.159f,FREIGHT_JOIST);
   m.drum(press+v(.043f,.153f,0),.071f,.057f,.057f,PATROL_TAPE,12);
   box(press+v(0,.049f,-.151f),.097f,.007f,.11f,PATROL_TAPE);
   V bell=counter+v(.611f,.057f,-.117f);
   m.drum(bell,.017f,.071f,.067f,FREIGHT_JOIST,12);
   m.drum(bell+Y*.017f,.053f,.063f,.029f,BRONZE,12);
   m.drum(bell+Y*.07f,.021f,.013f,.011f,PATROL_ALLOY,8);
   for(int k=0;k<5;k++)box(counter+v(-1.717f+.013f*k,.066f+.011f*k,-.09f+.007f*k),.147f,.011f,.21f,k%2?PATROL_TAPE:FREIGHT_WALL);
 }
 void canopy(){
   for(int k=0;k<5;k++){
     V light=passageLight(k);
     float z=light.z;
     m.seed=.12f+.71f*rnd(k+200);
     V roof=v(-16.15f,deck+3.928f,z);
     box(roof,5.57f,.336f,5.112f,FREIGHT_WALL);
     box(roof+X*2.723f-Y*.283f,.275f,.553f,5.117f,FREIGHT_GATE);
     for(int j=0;j<8;j++){
       box(roof+v(2.893f,-.282f,j*.627f-2.212f),.077f,.373f,.053f,FREIGHT_JOIST);
     }
     V column=v(-18.436f,deck,z-1.415f);
     box(column+Y*1.9f,.451f,3.8f,.39f,FREIGHT_WALL);
     box(column+Y*.397f,.63f,.794f,.54f,FREIGHT_JOIST);
     m.beam(column+Y*2.052f,column+v(2.31f,3.79f,0),.217f,FREIGHT_GATE);
     box(column+v(2.395f,3.592f,0),5.08f,.23f,.31f,FREIGHT_JOIST);
     box(light+Y*.129f,.52f,.217f,2.84f,FREIGHT_JOIST);
     for(int s:{-1,1}){
       V p=light+Z*(s*1.277f);
       pipe(p,p+Y*.517f,.028f,PATROL_ALLOY);
       lamp(light+X*(.116f*s),v(.113f,.096f,2.34f),k%3==0?.323f:.184f);
     }
     for(int j=0;j<=8;j++)box(light+Z*(.315f*j-1.26f),.53f,.217f,.028f,FREIGHT_JOIST);
   }
   for(int j=0;j<3;j++){
     V a=v(-16.713f-j*.271f,deck+3.497f,first+.5f);
     V b=v(a.x,a.y,last-.318f);
     pipe(a,b,.094f,j==1?BRONZE:FREIGHT_GATE);
     for(int k=0;k<9;k++){
       V p=a+Z*(k*3.f+.65f);
       pipe(p,p+Z*.137f,.125f,FREIGHT_JOIST);
       box(p+Y*.183f,.078f,.292f,.072f,FREIGHT_JOIST);
     }
   }
   V fill=passLight();
   box(fill+X*.071f,.104f,.291f,1.913f,FREIGHT_JOIST);
   box(fill+X*.023f,.077f,.224f,1.826f,FREIGHT_GATE);
   lamp(fill-X*.026f,v(.037f,.153f,1.737f),passLens);
   for(int s:{-1,1}){
     V pin=fill+v(.104f,0,.712f*s);
     pipe(pin,pin+Y*.22f,.027f,FREIGHT_JOIST);
     box(pin+Y*.212f,.103f,.116f,.097f,PATROL_ALLOY);
   }
   for(int k=-5;k<=5;k++)box(fill+v(-.032f,0,.168f*k),.048f,.235f,.012f,FREIGHT_JOIST);
   V key=inspectionLight();
   for(int s:{-1,1}){
     V pin=key+Z*(.627f*s);
     V root=pin+Y*.382f;
     pipe(pin,root,.037f,PATROL_ALLOY);
     box(root-X*.221f,.881f,.122f,.118f,FREIGHT_JOIST);
     m.beam(root-X*.545f+Y*.186f,root,.064f,PATROL_ALLOY);
   }
   box(key+Y*.095f,.437f,.208f,1.912f,FREIGHT_GATE);
   lamp(key-Y*.026f,v(.343f,.069f,1.821f),inspectionLens);
   for(int j=-4;j<=4;j++)box(key+Z*(.212f*j),.468f,.153f,.024f,FREIGHT_JOIST);
   V ticket=ticketLight();
   ticketDesk(ticket);
   box(ticket-Y*.921f+Z*.174f,4.478f,3.076f,.34f,FREIGHT_WALL);
   box(ticket-Y*.737f,3.742f,1.692f,.223f,FREIGHT_JOIST);
   lamp(ticket-Y*.737f-Z*.144f,v(3.564f,1.526f,.091f),.075f);
   for(int j=-3;j<=3;j++)box(ticket+v(j*.533f,-.737f,-.201f),.047f,1.55f,.08f,FREIGHT_JOIST);
   box(ticket+v(0,-1.616f,-.18f),4.101f,.116f,.619f,BRONZE);
   for(int j=0;j<11;j++)box(ticket+v(.314f*j-1.57f,-1.931f,-.055f),.081f,.608f,.144f,FREIGHT_JOIST);
   for(int s:{-1,1})box(ticket+v(s*1.872f,.693f,.179f),.214f,1.372f,.236f,FREIGHT_GATE);
   box(ticket+v(0,.614f,.123f),4.175f,.748f,.471f,FREIGHT_YELLOW);
   box(ticket+v(0,.62f,-.16f),3.445f,.508f,.14f,FREIGHT_NUMBER);
   lamp(ticket+v(0,.16f,-.161f),v(3.664f,.065f,.165f),.342f);
 }
 void roofWorks(){
   float top=deck+4.096f;
   V edge=v(-13.494f,top,first+.592f);
   float length=25.584f;
   for(int side:{0,1}){
     V base=edge-X*(5.34f*side);
     box(base+v(0,.064f,.5f*length),.196f,.132f,length,FREIGHT_JOIST);
     pipe(base+Y*.151f,base+Y*.151f+Z*length,.057f,PATROL_ALLOY);
   }
   for(int k=0;k<3;k++){
     V a=edge+v(-4.812f+.312f*k,.184f,.043f);
     V b=a+Z*(length-.3f);
     pipe(a,b,k==1?.11f:.137f,k==0?BRONZE:FREIGHT_GATE,12);
     for(V q:{a,b})pipe(q-Y*.27f,q,.123f,FREIGHT_GATE);
     for(int j=0;j<16;j++){
       V p=a+Z*(.341f+1.619f*j);
       pipe(p,p+Z*.087f,.168f,FREIGHT_JOIST,12);
       box(p-Y*.091f,.321f,.172f,.061f,FREIGHT_JOIST);
     }
   }
   for(int j=0;j<5;j++){
     V base=edge+v(-2.774f,0,2.52f+5.12f*j);
     m.seed=.21f+.67f*rnd(1575+j);
     box(base+v(0,.044f,2.53f),5.46f,.099f,.102f,FREIGHT_GATE);
     float reach=j==3?1.616f:3.353f;
     V unit=base+X*(.12f+.29f*(j%2));
     box(unit+Y*.092f,2.19f,.184f,reach,FREIGHT_JOIST);
     box(unit+Y*.327f,2.086f,.331f,reach-.148f,FREIGHT_GATE);
     box(unit+Y*.473f,1.937f,.066f,reach-.225f,PATROL_RUBBER);
     for(int i=1;i<reach*6-1;i++){
       V p=unit+v(0,.522f,-reach*.5f+.074f+.162f*i);
       box(p,1.891f,.071f,.086f,FREIGHT_JOIST);
     }
     box(unit+Y*.541f,.182f,.107f,reach-.073f,FREIGHT_GATE);
     for(int s:{-1,1}){
       V pad=unit+v(.963f*s,.514f,.291f*reach);
       box(pad,.127f,.086f,.62f,FREIGHT_YELLOW);
       V a=unit+v(-1.04f,.241f,.347f*s),b=base+v(-1.889f,.202f,.347f*s);
       pipe(a,b,.076f,BRONZE);
       V p=unit+v(.71f*s,.021f,reach*.5f+.119f);
       box(p,.512f,.066f,.132f,FREIGHT_GATE);
     }
     V grate=base+X*2.235f;
     box(grate,.688f,.049f,4.987f,FREIGHT_JOIST);
     for(int k=-13;k<=13;k++){
       box(grate+v(0,.029f,.177f*k),.649f,.053f,.061f,k==11?FREIGHT_YELLOW:FREIGHT_GATE);
     }
   }
 }
 void regulator(V p){
   m.seed=.482f;
   box(p-X*.133f,.281f,1.323f,1.117f,FREIGHT_JOIST);
   box(p+X*.028f,.086f,1.296f,1.021f,FREIGHT_GATE);
   for(int s:{-1,1}){
     box(p+v(.072f,.033f,s*.481f),.191f,1.311f,.061f,FREIGHT_JOIST);
     for(float y:{-.566f,.614f}){
       V bolt=p+v(.151f,y,s*.481f);
       pipe(bolt,bolt+X*.035f,.023f,PATROL_ALLOY,6);
     }
   }
   V body=p+v(.236f,-.523f,-.204f);
   m.drum(body,.98f,.152f,.152f,FREIGHT_GATE,22);
   for(int k=0;k<8;k++){
     V rib=body+Y*(.115f*k+.092f);
     m.drum(rib,.023f,.17f,.17f,k==4?FREIGHT_YELLOW:FREIGHT_JOIST,22);
   }
   for(int s:{-1,1}){
     V end=body+Y*(s==1?.96f:-.04f);
     m.drum(end,.064f,.176f,.176f,BRONZE,22);
     V run=end+Y*(.029f+s*.16f);
     pipe(end+Y*.03f,run,.073f,FREIGHT_JOIST,15);
     pipe(run,run-X*.617f,.072f,FREIGHT_JOIST,15);
     pipe(run-X*.39f,run-X*.346f,.094f,FREIGHT_GATE,15);
     for(int i=0;i<6;i++){
       V a=end+v(.136f*cosf(i*PI/3),-.016f,.136f*sinf(i*PI/3));
       m.drum(a,.104f,.014f,.014f,PATROL_ALLOY,6);
     }
   }
   V tap=p+v(.206f,.364f,.218f);
   box(tap-X*.088f,.211f,.446f,.368f,FREIGHT_GATE);
   pipe(tap,tap+X*.099f,.151f,FREIGHT_YELLOW,22);
   pipe(tap+X*.092f,tap+X*.114f,.128f,PATROL_RUBBER,22);
   pipe(tap+X*.109f,tap+X*.119f,.111f,PATROL_TAPE,22);
   V dial=tap+X*.126f;
   for(int i=-5;i<=5;i++){
     V axis=v(0,cosf(.48f*i),sinf(.48f*i));
     m.beam(dial+axis*.079f,dial+axis*.104f,.009f,i>3?OXIDE:PATROL_RUBBER);
   }
   m.beam(dial+v(.007f,-.019f,-.023f),dial+v(.007f,.073f,.041f),.013f,PATROL_RUBBER);
   pipe(dial-X*.012f,dial+X*.021f,.02f,BRONZE,10);
   for(int k=0;k<2;k++){
     V foot=p+v(.178f+.042f*k,-.871f,.16f+k*.158f);
     pipe(foot,foot+Y*1.082f,.044f,k?BRONZE:FREIGHT_YELLOW,13);
     for(float y:{.215f,.782f,1.012f})m.drum(foot+Y*y,.062f,.055f,.055f,PATROL_RUBBER,11);
     pipe(foot,foot-X*.581f,.047f,FREIGHT_GATE);
   }
   box(p+v(.151f,-.141f,.211f),.181f,.164f,.383f,FREIGHT_JOIST);
   box(p+v(.204f,-.148f,.224f),.088f,.082f,.243f,FREIGHT_YELLOW);
 }
 void exchange(V p){
   m.seed=.175f;
   box(p,.593f,1.523f,1.067f,FREIGHT_JOIST);
   for(int i=0;i<3;i++){
     V section=p+v(.232f,.131f,.29f*(i-1));
     box(section,.177f,1.124f,.277f,FREIGHT_GATE);
     box(section+v(.092f,.193f,0),.021f,.593f,.211f,PATROL_RUBBER);
     for(int j=0;j<7;j++){
       V slot=section+v(.119f,.43f-.079f*j,0);
       box(slot,.058f,.044f,.19f,FREIGHT_JOIST);
       if((i*3+j)%5==0)lamp(slot+v(.035f,0,-.053f),v(.018f,.016f,.041f),i==0?.341f:.578f);
     }
     V key=section+v(.103f,-.243f,.011f);
     box(key,.087f,.162f,.173f,FREIGHT_JOIST);
     box(key+X*.059f,.07f,.093f,.093f,i==0?FREIGHT_YELLOW:PATROL_RUBBER);
     for(int s:{-1,1}){
       V base=section+v(.048f,.512f*s,.083f*s);
       pipe(base,base+X*.067f,.018f,PATROL_ALLOY,6);
     }
     V elbow=section+v(-.217f,.811f+.069f*i,.013f);
     pipe(elbow-Y*.273f,elbow,.041f,PATROL_RUBBER);
     pipe(elbow,elbow-X*.427f,.039f,PATROL_RUBBER);
     pipe(elbow-Y*.181f,elbow-Y*.135f,.054f,BRONZE);
   }
   for(int j=0;j<4;j++)box(p+v(.315f,-.464f-j*.067f,0),.076f,.035f,.817f,FREIGHT_GATE);
   V side=p-Z*.556f;
   box(side,.537f,1.46f,.082f,FREIGHT_GATE);
   for(int j=-4;j<=4;j++)box(side+v(.036f,.077f*j,-.047f),.383f,.035f,.066f,FREIGHT_JOIST);
 }
 void services(){
   for(int s:{-1,1}){
     V wall=v(gateX+.32f,deck+1.846f,gateZ+s*3.23f);
     box(wall,.347f,3.682f,2.38f,FREIGHT_WALL);
     box(wall+v(.185f,-.248f,0),.071f,2.847f,2.119f,FREIGHT_GATE);
     for(int k=0;k<8;k++){
       box(wall+v(.232f,-.326f,k*.249f-.872f),.084f,2.612f,.057f,FREIGHT_JOIST);
     }
     box(wall-X*.85f,.639f,3.704f,2.381f,FREIGHT_JOIST);
     V panel=wall+v(.61f,-.921f,-s*.397f);
     if(s<0)regulator(panel);
     else exchange(panel);
     pipe(panel-Y*.322f,panel-Y*.925f,.213f,FREIGHT_JOIST,14);
     for(int k=0;k<3;k++){
       V a=wall+v(.321f,-1.842f,s*(.42f+.18f*k)),b=a+Y*(2.81f+.159f*k);
       pipe(a,b,.062f,k==0?BRONZE:PATROL_RUBBER);
       pipe(b,b-X*.285f,.064f,PATROL_RUBBER);
       for(int j=0;j<4;j++)pipe(a+Y*(.36f+.61f*j),a+Y*(.41f+.61f*j),.078f,PATROL_ALLOY);
     }
   }
   for(int i=0;i<3;i++){
     V base=v(-15.27f,deck,-107.39f+i*1.268f);
     float h=i==1?1.314f:.769f;
     m.seed=rnd(3544+i);
     box(base+Y*(h*.5f),1.479f,h,1.168f,FREIGHT_GATE);
     for(int s:{-1,1}){
       box(base+v(.716f,h*.5f,s*.53f),.077f,h+.01f,.098f,FREIGHT_JOIST);
       box(base+v(.741f,h*.5f,s*.327f),.048f,h,.073f,FREIGHT_YELLOW);
       box(base+v(0,h,s*.325f),1.536f,.045f,.076f,FREIGHT_YELLOW);
     }
     box(base+v(.753f,h*.51f,0),.031f,.21f,.339f,PATROL_ALLOY);
   }
   for(int k=0;k<4;k++){
     V a=v(-14.719f-.111f*k,deck+3.517f,-105.9f);
     float sag=.78f+.112f*k;
     V lastPoint=a;
     for(int i=1;i<=27;i++){
       float u=i/27.f;
       V p=a+v(-.27f*u,-4*sag*u*(1-u),11.38f*u);
       pipe(lastPoint,p,.018f+.005f*(k%2),k==1?BRONZE:PATROL_RUBBER,7);
       lastPoint=p;
     }
     pipe(a,a+Y*.36f,.023f,FREIGHT_JOIST);
     pipe(lastPoint,lastPoint+Y*.36f,.023f,FREIGHT_JOIST);
   }
 }
 void build(){
   foundations();
   canopy();
   roofWorks();
   arch();
   services();
 }
 void people(float time){
   float t=patrolTime(time);
   for(int id:{0,1})Officer(m,patrol(id),id,t).draw();
 }
};
}
