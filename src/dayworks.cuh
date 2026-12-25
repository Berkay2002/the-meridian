#pragma once
D V cutMap(V p,float footprint,V colour,float sun){
 float r2=p.x*p.x+p.z*p.z;
 if(p.y<-191000||r2>1.4884e12f)return colour;
 V q=survey::chart(p);
 float px=footprint;
 float weight=ease(1220000,731000,sqrtf(r2))*ease(12600,810,px);
 float trunk=0,rail=0,lamps=0;
 for(int k=0;k<4;k++){
    bool vertical=survey::longitudinal(k);
    float t=vertical?q.z:q.x;
    float cross=(vertical?q.x:q.z)-survey::crossing(k,t);
    float width=survey::gauge(k);
    float distance=fabsf(cross);
    float hub=ease(.31f,.71f,hash2(t*.00022f,12*k));
    float inner=ease(width+.63f*px,width*.8f-.42f*px,distance);
    trunk+=inner*width/(width+.27f*px);
    float strip=fabsf(distance-.91f*width);
    rail+=ease(.24f*width+px,0,strip)*.24f*width/(.24f*width+px);
    lamps+=inner*hub*width/(width+px);
 }
 float old=survey::freightClear(q);
 float wells=ease(480+.73f*px,-180-.31f*px,old)*1450/(1450+px);
 float sidings=ease(620+px,0,fabsf(old-290))*620/(620+px);
 V shade=colour*(1-sat(.817f*trunk+.74f*wells));
 V station=v(.078f,.119f,.135f)*(rail+.36f*sidings)*sun+v(.138f,.064f,.021f)*lamps;
 return mix(colour,shade+station,weight*ease(.026f,.135f,sun));
}

D V metroSurface(const Settlement& city,V colour,float footprint,float sun){
 float u=city.u,w=city.w,seed=city.seed;
 float px=footprint/158000;
 bool homeward=P.time>100;
 float visible=ease(.138f,.015f,px)*ease(.028f,homeward?.105f:.26f,sun);
 if(visible<=0)return colour;
 float area=hash2(59*seed,31);
 float age=hash2(219*seed,-17);
 float foundry=ease(.38f,.76f,area);
 float dense=ease(.27f,.87f,age);
 float blockA=(u+.618f)*4.77f;
 float blockB=(w+.641f)*5.31f;
 float route=hash2(floorf(blockB),139*seed);
 float block=hash2(blockA,blockB+17);
 float warm=ease(.19f,.81f,.63f*age+.37f*block);
 V tone=mix(v(.733f,.889f,.992f),v(1.047f,.931f,.748f),warm);
 float roof=.51f+.49f*dense+.27f*foundry+.26f*(block-.47f);
 if(!homeward){
   warm=ease(.31f,.94f,.21f*age+.79f*block);
   tone=mix(v(.614f,.82f,1.09f),v(1.02f,.93f,.79f),warm);
   roof=.77f+.13f*dense+.09f*foundry+.42f*(block-.47f);
 }
 float low=homeward?ease(.44f,.13f,sun):0;
 float lot=hash2(blockA*2,blockB*2+41);
 float fine=ease(.023f,.007f,px)*low*1.7f;
 float alley=fmaxf(line(blockA*2+.5f,.075f),line(blockB*2+.5f,.075f));
 roof*=1+fine*(1.1f*(lot-.5f)-.46f*alley);
 float throat=ease(.046f+px,.0f,city.gap)*.046f/(.046f+px);
 float coping=ease(.014f+px,0,fabsf(city.gap-.05f))*.014f/(.014f+px);
 float cut=ease(.032f+px,.0f,fabsf(w+.071f*u-.031f))*.032f/(.032f+px);
 float width=.027f+.042f*foundry;
 float across=fract(blockB)-.5f;
 float road=ease(width+px*5,0,fabsf(across))*width/(width+px*5);
 float belt=throat*(.47f+.49f*area)+cut*(.41f+.42f*age)+road*(.29f+.61f*route);
 float stripe=ease(.029f+px*5,0,fabsf(across-width))*.029f/(.029f+px*5);
 V out=colour*tone*roof*(1-.82f*sat(belt*mix(1.f,1.3f,low)));
 float highlight=.16f*coping*(.38f+.62f*route)+.098f*stripe*foundry;
 out=out+v(.94f,.919f,.81f)*highlight*sun;
 float x=fract(blockA),z=fract(blockB);
 float bay=ease(.09f,.19f,x)*ease(.88f,.76f,x)*ease(.012f,.114f,z)*ease(.43f,.36f,z);
 float vent=line(6*x,.32f)*ease(.021f,.005f,px);
 float bank=ease(.54f,.81f,block)*bay*ease(.083f,.028f,px);
 out=mix(out,out*.48f+v(.217f,.201f,.162f)*(sun*(.31f+.73f*vent)),bank);
 return mix(colour,out,.897f*visible);
}
