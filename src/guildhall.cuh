#pragma once
D V guildFinish(V p,V n,V d,Face f,float px,V& base,float& gloss){
 float seed=f.seed,u=p.x*n.z-p.z*n.x,h=p.y;
 float face=ease(.53f,.84f,fabsf(n.y));
 u=mix(u,p.x,face);
 h=mix(h,p.z,face);
 float close=ease(4.5f,.64f,px);
 float distant=ease(14.4f,3.8f,px);
 float macula=noise(p*v(.016f,.008f,.019f));
 float streak=noise(p*v(.169f,.012f,.211f));
 float damp=ease(.41f,.76f,.59f*macula+.41f*streak);
 if(f.mat==TRAVERTINE){
   float b=h*.317f,x=u*.175f+.38f*hash2(b,seed*71);
   float block=hash2(x,b);
   float seam=fmaxf(line(x+.5f,.026f),line(b+.5f,.037f))*close;
   float vein=noise(p*v(.23f,.69f,.28f));
   float stain=ease(.48f,.78f,.73f*macula+.27f*vein);
   float iron=ease(.57f,.83f,.57f*streak+.43f*macula);
   float stone=(.89f+.21f*block+.075f*vein-.244f*damp)*(1-seam*.69f);
   base=mix(v(.48f,.423f,.338f),v(.254f,.19f,.126f),stain);
   base=mix(base,v(.107f,.176f,.162f),iron*.72f)*stone;
   gloss=.086f+stain*.061f;
   return rgb(0);
 }
 float floor=(h+seed*3.18f)/4.21f;
 float bay=(u+19.f*seed)/(2.24f+.61f*seed),suite=bay*.16666667f;
 float wing=hash2(suite*.25f,floor*.0714f);
 float room=hash2(suite,floor),office=hash2(bay*.5f,floor);
 float block=hash2(suite,floor*.143f);
 float window=hash2(bay,floor);
 float row=fract(floor),col=fract(bay);
 float cornice=ease(.03f,.148f,row)*ease(.96f,.86f,row);
 float pillar=ease(.024f,.103f,col)*ease(.977f,.913f,col);
 float lintel=1-line(suite+.5f,.071f)*distant;
 float apron=1-line(floor*.142857f+.5f,.046f)*distant;
 float pane=mix(.746f,pillar*cornice,close)*lintel*apron*(1-face);
 float mullion=1-line(suite+.5f,.017f)*distant;
 float mark=fract(bay+.361f*(d.x*n.z-d.z*n.x)),rack=fract(floor+.352f*d.y);
 float shade=ease(.082f,.196f,mark)*ease(.947f,.822f,mark);
 float inside=ease(.032f,.255f,rack)*ease(.967f,.714f,rack)*(.28f+.72f*shade);
 inside+=.49f*line(rack-.229f,.043f);
 float illuminated=ease(.528f,.755f,.411f*room+.156f*window+.235f*office+.198f*block);
 float day=ease(.082f,.573f,P.sun.y);
 V trim=mix(v(.042f,.066f,.077f),v(.19f,.169f,.128f),wing)*(.66f+.337f*mullion);
 V glass=mix(v(.007f,.028f,.036f),v(.031f,.115f,.135f),.47f*wing+.26f*window+.27f*block);
 float reflection=.267f+.117f*block-.078f*damp;
 base=mix(trim,glass,pane)*(1-.31f*damp);
 gloss=mix(.126f,reflection,pane);
 V lamp=mix(v(1.63f,.841f,.27f),v(.494f,.816f,1.05f),ease(.39f,.71f,.64f*room+.36f*wing));
 float lit=mix(.188f,illuminated,distant)*mix(.54f,inside,close);
 return lamp*(lit*(1-.83f*day)*pane);
}
