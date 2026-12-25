#pragma once
D V ferryLight(U mat){
 if(mat==FERRY_BOARDING)return v(1.696f,1.038f,.431f);
 if(mat==FERRY_THRUST)return v(.153f,.723f,1.31f);
 if(mat==FERRY_HOT)return v(2.39f,5.46f,8.05f);
 if(mat==FERRY_CABIN)return v(.38f,.233f,.09f);
 return rgb(0);
}
D V ferryTrim(V p,V n,V d,Face f,float px,float shutter,V& base,float& gloss){
 Cam ship=ferryPose(P.time+shutter/48.f);
 V q=packet::local(ship,(p-ship.o)/ferryScale);
 V local=packet::local(ship,n);
 float front=fabsf(local.x),side=fabsf(local.z),up=fabsf(local.y);
 float width=px/(ferryScale*fmaxf(.23f,-dot(d,n)));
 float a=front>fmaxf(side,up)?q.z:q.x;
 float b=up>fmaxf(front,side)?q.z:q.y;
 V enamel;
 float k=f.seed;
 float edge=powf(1-sat(-dot(d,n)),3.45f);
 float close=ease(.87f,.137f,width);
 switch(f.mat){
   case FERRY_PORCELAIN:enamel=v(.513f,.469f,.374f);gloss=.275f;break;
   case FERRY_STEEL:enamel=v(.248f,.273f,.278f);gloss=.343f;break;
   case FERRY_GRAPHITE:enamel=v(.069f,.072f,.071f);gloss=.148f;break;
   case FERRY_INDIGO:enamel=v(.079f,.115f,.135f);gloss=.249f;break;
   case FERRY_COPPER:enamel=v(.338f,.194f,.081f);gloss=.44f;break;
   case FERRY_RED:enamel=v(.287f,.052f,.021f);gloss=.207f;break;
   case FERRY_DARK:
       base=v(.019f,.019f,.023f);gloss=.078f;return rgb(0);
   case FERRY_GLASS:case FERRY_CABIN:{
       float blind=packetSlot(.415f*a,.124f,.415f*width)*close;
       float desk=ease(.691f,.83f,hash2(a*.91f,b*2.7f))*close;
       base=v(.018f,.033f,.039f)*(.64f+.78f*k);gloss=.569f+.26f*edge;
       float warmth=f.mat==FERRY_CABIN?.087f+.52f*k:.009f;
       float lit=mix(.81f+.32f*k,1-.747f*blind-.27f*desk,close);
       V cabins=mix(v(.311f,.286f,.189f),v(1.16f,.679f,.253f),ease(.031f,.83f,k));
       float canopy=ease(4.29f,7.23f,q.y);
       float bounce=sat(local.y+.17f)*(.18f+.53f*edge)*canopy;
       V highlight=mix(v(.079f,.139f,.182f),v(.527f,.671f,.846f),sat(1.16f*local.y));
       base=mix(base,v(.049f,.096f,.127f),.61f*canopy);
       return cabins*(warmth*lit*mix(1.f,.27f,canopy))+highlight*(.37f*edge+bounce);
   }
   default:base=v(.033f,.041f,.046f);gloss=.11f;return ferryLight(f.mat);
 }
 float band=hash2(b*.472f,36);
 float u=(a-.38f*b*ease(16,31,q.x))*(.218f+.157f*band)+.83f*band;
 float v0=b*.472f+.08f;
 float rivet=packetSlot(u,.013f,width*.316f);
 float join=packetSlot(v0,.019f,width*.472f);
 float service=hash2(u,v0);
 float ridge=.64f*fmaxf(join,rivet);
 float trim=packetSlot(u+.031f,.011f,width*.316f);
 float cover=packetSlot(.71f*a,.047f,width*.71f)*ease(.31f,.79f,hash2(u*.55f,2+v0));
 float scuff=noise(q*v(.256f,1.94f,2.117f));
 float grime=noise(q*v(.082f,.289f,.369f));
 float wash=ease(.64f,.97f,.46f*service+.72f*grime);
 float streak=wash*ease(.24f,.849f,.83f*scuff+.346f*grime);
 float heat=ease(-25,-48,q.x)*ease(11.9f,15.2f,fabsf(q.z));
 float salt=.511f+.531f*k+.32f*(grime-.25f);
 float body=1-ease(6.51f,11.38f,fabsf(q.z));
 float bleed=body*ease(3.06f,1.09f,fabsf(q.y-.37f));
 float patina=hash2(a*.163f,5+b*.32f);
 float scar=packetSlot(.072f*a+.063f*q.y,.029f,width*.072f)*ease(.31f,.73f,patina);
 float anodized=ease(.67f,.932f,patina)*ease(.61f,.96f,body);
 enamel=mix(enamel,v(.111f,.132f,.137f),.271f*anodized);
 salt*=1-.126f*bleed-.392f*scar;
 float seam=(1-.74f*ridge-.103f*cover+.168f*trim)*(.937f+.299f*(service-.37f));
 V oxide=mix(v(.217f,.133f,.064f),v(.337f,.349f,.318f),scuff);
 enamel=mix(enamel,oxide,sat(.367f*streak+.359f*trim*close));
 base=enamel*(salt*(1-.37f*heat)*mix(1.f,seam,close));
 gloss*=.741f+.38f*scuff-.293f*streak;
 return rgb(0);
}
D V bodyLight(V pos,V n,V d,float shutter){
 Cam ship=ferryPose(P.time+shutter/48.f);
 V q=packet::local(ship,(pos-ship.o)/ferryScale);
 V local=packet::local(ship,n);
 V amber=v(.277f,.148f,.061f);
 V guide=v(.124f,.256f,.301f);
 float deck=ease(3.76f,.19f,fabsf(q.y-.94f))*ease(12.64f,8.91f,fabsf(q.z))
            *ease(5.77f,8.57f,fabsf(q.z));
 V root=ferryLip(q.z<0?-1:1);
 float separation=len(q-root);
 float throat=ease(9.1f,2.38f,separation)*(.29f+sat(dot(local,unit(root-v(2.7f,0,0)-q))));
 float rim=powf(1-sat(-dot(d,n)),2.84f);
 float returnLight=sat(-.68f*local.y+.22f);
 float sunward=sat(dot(P.sun,n));
 return amber*(deck*.62f+returnLight*.59f)+guide*(throat*1.478f+returnLight*.244f)+
     v(.481f,.623f,.741f)*(rim*(.357f+.694f*sunward));
}
D V thrustHaze(V o,V d,float t,float shutter){
 Cam frame=ferryPose(P.time+shutter/48.f);
 V eye=packet::local(frame,(o-frame.o)/ferryScale);
 V ray=packet::local(frame,d);
 float end=t/ferryScale;
 V centre=eye+v(56,0,0);
 V pass=centre+ray*fminf(end,fmaxf(0,-dot(centre,ray)));
 if(dot(pass,pass)>2025)return rgb(0);
 V radiance=rgb(0);
 for(int side=-1;side<=1;side+=2){
    V delta=eye-ferryLip(side);
    float near=fminf(end,fmaxf(0,-dot(delta,ray)));
    V residual=delta+ray*near;
    if(dot(residual,residual)>900)continue;
    V cone=v(1,.039f,-.027f*side);
    float skin=.84f+.16f*sinf(9.71f*(P.time+shutter/48.f)+side*1.7f);
    for(int k=0;k<3;k++){
       float radius=k==0?1.67f:k==1?2.16f:3.74f;
       float axial=k==0?1.52f:k==1?4.681f:10.73f;
       float shift=k==0?.93f:k==1?3.281f:7.88f;
       V scale=v(1.f/axial,1.f/radius,1.f/radius);
       V origin=(delta+cone*shift)*scale;
       V travel=ray*scale;
       float inv=rsqrtf(dot(travel,travel));
       float proj=-dot(origin,travel)*inv;
       V offset=origin+travel*(proj*inv);
       float r2=dot(offset,offset);
       if(r2>8)continue;
       float farEdge=erff(end/inv-proj);
       float depth=.886227f*inv*fmaxf(0,erff(proj)+farEdge);
       V gas=k==0?v(.307f,.562f,.776f):k==1?v(.042f,.138f,.216f):v(.003f,.0093f,.0164f);
       radiance=radiance+gas*(skin*depth*expf(-r2));
    }
 }
 return radiance*ease(29.1f,34,P.time)*ease(45,40.5f,P.time);
}
