#pragma once

D V polishedRail(V p,V n,float px,V& base,float& gloss){
 float run=noise(p*v(18,34,2));
 float blemish=noise(p*v(62,93,15));
 float streaks=noise(p*v(93,143,3.8f));
 float stroke=ease(.042f,.004f,px);
 float grain=(.62f*streaks+.38f*blemish-.5f)*stroke;
 float wear=sat(.64f*run+.46f*grain+.193f*n.y+.252f*fabsf(n.y));
 float film=ease(.71f,.35f,run+.221f*n.y+grain*.69f);
 V bronze=mix(v(.071f,.043f,.025f),v(.352f,.204f,.085f),wear);
 V oxide=mix(v(.043f,.036f,.029f),v(.046f,.084f,.078f),blemish);
 V burnished=mix(bronze,oxide,.7f*film);
 base=burnished*(.85f+.39f*blemish+.421f*grain);
 gloss=.161f+.38f*wear;
 return rgb(0);
}

D V portraitColour(V x,V n,V d,Face f,float px,float shutter,V& base,float& gloss){
 int address=int(f.seed);
 int group=address&1,slot=address>>1;
 const PortraitPose& a=P.portraits[group][0][slot];
 const PortraitPose& b=P.portraits[group][1][slot];
 V p=localPoint(x,a.head,b.head,shutter,a.stature);
 float detail=ease(.0064f,.0017f,px/a.stature);
 float grain=noise(p*v(162,183,170)+v(31,a.identity*.621f,17));
 float jaw=fabsf(p.x);
 float forward=ease(-.019f,.029f,p.z);
 if(f.mat==TRESS){
    float angle=atan2f(p.x,p.z+.012f);
    float ridge=noise(v(angle*12.7f+27*p.y,p.y*21.f,34*p.z));
    float fibre=.33f*grain+.67f*ridge;
    float tips=ease(.011f,.069f,p.y);
    float pigment=a.hair*a.hair;
    V dye=mix(v(.012f,.008f,.006f),v(.262f,.153f,.083f),fminf(1,pigment));
    if(a.hair>1)dye=mix(v(.071f,.069f,.067f),v(.39f,.38f,.36f),a.hair-1);
    float fade=ease(.031f,.043f,jaw)*ease(.038f,.003f,p.y);
    V natural=mix(dye,v(.091f,.081f,.063f),a.stubble*fade*(.32f+.68f*detail*grain));
    float sweep=.69f+.71f*tips+.65f*(fibre-.5f);
    base=natural*sweep;
    gloss=.086f+.09f*ridge;
    float band=powf(sat(dot(n,unit(v(.64f,.53f,.52f)-d))),14.f);
    return v(.74f,.551f,.361f)*(band*(.068f+.19f*fibre)*tips);
 }
 float socket=ease(.017f,.006f,fabsf(jaw-.0173f))*ease(.0127f,.003f,fabsf(p.y+.0017f));
 float fold=ease(.0063f,.0016f,fabsf(jaw+.357f*(p.y+.031f)-.0149f))*ease(.014f,.004f,fabsf(p.y+.031f));
 float blush=ease(.018f,.004f,fabsf(jaw-.024f))*ease(.022f,.005f,fabsf(p.y+.019f));
 float warmth=sat(blush*.69f+.73f*ease(.056f,.062f,p.z)+.86f*ease(.041f,.047f,jaw));
 float fine=noise(p*v(412,396,473));
 float mottle=noise(p*v(58,74,63));
 V pigment=mix(v(.143f,.053f,.031f),v(.555f,.298f,.185f),a.pigment);
 V skin=pigment*mix(rgb(1),v(1.11f,.842f,.794f),warmth);
 skin=skin*((.912f+.188f*mottle+.137f*(grain-.5f)*detail)*(1-forward*(.21f*socket+.09f*fold)));
 float hollow=ease(.0098f,.0024f,fabsf(p.y+.0082f))*ease(.0125f,.0035f,fabsf(jaw-.0155f))*forward;
 skin=skin*mix(rgb(1),v(.80f,.76f,.86f),hollow);
 float brow=ease(.017f,.034f,p.y)*ease(-.01f,.03f,p.z);
 skin=skin*mix(rgb(1),v(1.05f,1.02f,.93f),brow);
 float spots=ease(.70f,.86f,noise(p*v(610,590,560)+v(a.identity*.37f,3,8)))*blush;
 skin=skin*mix(rgb(1),v(.80f,.66f,.60f),spots*ease(.35f,.7f,a.pigment)*detail);
 float cheekLine=-.0168f-.0041f*grain-.58f*fmaxf(0,.034f-jaw);
 float jawLine=ease(cheekLine+.007f,cheekLine-.005f,p.y);
 float upper=ease(.0201f,.0093f,jaw)*ease(.0063f,.0028f,fabsf(p.y+.0308f));
 float sideburn=ease(.035f,.043f,jaw)*ease(.026f,-.004f,p.y);
 float lip=ease(.016f,.007f,jaw)*ease(.007f,.002f,fabsf(p.y+.0374f));
 float beard=a.stubble*sat(fmaxf(jawLine,fmaxf(upper,sideburn))-.83f*lip)*ease(-.017f,.011f,p.z);
 float bristle=.48f+.197f*grain+.46f*detail*(fine-.5f);
 base=mix(skin,mix(v(.024f,.021f,.021f),v(.105f,.070f,.045f),a.hair*a.hair),sat(beard*bristle));
 gloss=(.067f+.034f*grain)*(1-.54f*beard);
 return rgb(0);
}

D void fittingLight(V pos,V n,V d,V origin,Face f,U seed,float shutter,V& base,V& ambient,V& light){
 bool skin=f.mat==COMPLEXION||f.mat==SKIN||f.mat==LIP;
 bool hair=f.mat==HAIR||f.mat==TRESS;
 bool eye=f.mat==SCLERA||f.mat==IRIS;
 bool wool=f.mat==TWILL||f.mat==KNIT;
 float window=ease(49.84f,45.31f,pos.x);
 float nearRail=ease(46.43f,44.82f,pos.x)*ease(1.67f,.18f,fabsf(pos.y-1683.55f));
 float fade=ease(1682.25f,1683.95f,pos.y);
 float fres=powf(1-sat(-dot(n,d)),3.6f);
 V bulb=unit(v(-.61f,.48f,.64f));
 V sun=unit(v(-.46f,.68f,.571f)+v(rnd(seed+268)-.5f,rnd(seed+269)-.5f,rnd(seed+270)-.5f)*.71f);
 float ratio=skin?.31f:.063f;
 float key=sat((dot(n,sun)+ratio)/(1+ratio));
 float back=sat(dot(n,unit(v(.81f,.46f,.135f)))+.14f);
 float edgeLight=back*fres;
 Face other;
 float dist;
 V scatter=unit(n+unit(v(rnd(seed+271),rnd(seed+272),rnd(seed+273))-rgb(.5f)));
 float occ=0;
 if(trace(origin,scatter,other,dist,shutter,false,.001f))
    occ=.49f*ease(.096f,.001f,dist)+.51f*ease(.58f,.012f,dist);
 if(key>0&&trace(origin,sun,other,dist,shutter,false,.001f)&&dist<.62f)
    key*=skin?.285f:.095f;
 float clear=1-occ*.91f;
 V above=v(.671f,.774f,.93f)*((skin?1.57f:1.04f)*key*(.153f+.773f*window)*(.41f+.69f*fade));
 V street=v(.904f,.397f,.163f)*((.051f+.241f*nearRail)*sat(.34f-.83f*n.y));
 V warm=v(1.52f,.756f,.271f);
 ambient=ambient*(skin?.516f:.678f)+above+street+warm*(back*(.11f+.27f*window));
 ambient=ambient*clear;
 light=light*(.42f+.58f*clear);
 if(skin){
   if(f.mat==SKIN)base=mix(v(.151f,.050f,.028f),v(.586f,.279f,.167f),f.seed);
   float lip=f.mat==LIP?.32f:1.f;
   float scatter=sat((.43f-dot(n,bulb))*.956f);
   float spec=powf(sat(dot(n,unit(bulb-d))),22);
   float ear=ease(.84f,1.f,fres);
   ambient=ambient+v(.507f,.17f,.089f)*((.11f*scatter+.11f*ear)*(.43f+.57f*clear));
   light=light+v(.865f,.843f,.784f)*(.072f*spec*window*clear*lip);
   base=base*v(.947f,.938f,.972f);
 }else if(eye){
   float catchLight=powf(sat(dot(n,unit(bulb-d))),42.f);
   light=light+v(.694f,.79f,.91f)*(catchLight*1.164f*clear);
 }else if(wool){
   base=base*v(.893f,.879f,.922f);
   light=light+v(.146f,.211f,.267f)*(.206f*fres*key*clear);
 }
 light=light+warm*((hair?.384f:skin?.153f:.071f)*edgeLight*clear);
}
