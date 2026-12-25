#pragma once
namespace crossings {
FN bool surface(U mat){return mat>=SPAN_STEEL&&mat<=SPAN_LAMP;}
D V coatColour(float seed,float& tone){
 float band=fminf(2.999f,3*seed);
 tone=fract(band);
 return band<1?mix(v(.216f,.058f,.031f),v(.372f,.103f,.047f),tone):
        band<2?mix(v(.391f,.361f,.292f),v(.613f,.571f,.468f),tone):
               mix(v(.047f,.124f,.129f),v(.108f,.227f,.221f),tone);
}
D float lampPool(float along){
 float a=(fract(along/bay)-.5f)*bay;
 return 1/(1+.27f*a*a);
}
D V roomColour(float key){
 return key<.62f?mix(v(1.13f,.61f,.262f),v(1.34f,.841f,.452f),key*1.61f):
        key<.86f?v(.571f,.812f,.836f):v(1.21f,.452f,.197f);
}
D V finish(V x,V n,V d,Face f,float px,V& base,float& gloss){
 bool flat=fabsf(n.y)>.65f,front=fabsf(n.z)>fabsf(n.x);
 float u=flat||front?x.x:x.z,w=flat?x.z:x.y;
 float keep=ease(.46f,.05f,px),broad=ease(2.4f,.3f,px);
 float stain=noise(x*v(.31f,.047f,.31f)),grit=noise(x*3.7f),grime=noise(x*.061f+v(3,17,5));
 if(f.mat==SPAN_LAMP){
   base=rgb(.3f);gloss=.12f;
   return mix(v(3.41f,1.89f,.77f),v(2.71f,2.13f,1.39f),f.seed);
 }
 if(f.mat==SPAN_STEEL){
   float tone;V coat=coatColour(f.seed,tone);
   float plate=mix(.5f,hash2(u*.227f+7*tone,w*.71f),keep);
   float joint=line(u*.227f+7*tone+.5f,.012f)*keep;
   float rivets=line(u*2.9f,.17f)*line(w*2.3f,.17f)*ease(.11f,.02f,px);
   float runs=ease(.51f,.77f,.63f*stain+.37f*grime);
   float bare=ease(.62f,.81f,.45f*grit+.55f*stain)*keep;
   base=coat*(.79f+.31f*plate);
   base=mix(base,v(.094f,.057f,.036f),.58f*runs*broad+.21f*(1-broad));
   base=mix(base,v(.187f,.093f,.045f),.6f*bare);
   base=base*(1-.55f*joint+.4f*rivets);
   gloss=.21f+.13f*(1-runs);
   return rgb(0);
 }
 if(f.mat==SPAN_ROOF){
   float slope=front?x.y:x.z;
   float course=fabsf(n.x)>.5f?x.z:x.x;
   float seam=mix(.17f,line(course*1.35f+.5f,.1f),ease(.36f,.09f,px));
   float leaf=mix(.5f,hash2(course*.338f,slope*.21f+9*f.seed),broad);
   float patina=ease(.27f,.71f,.41f*f.seed+.36f*grime+.23f*stain);
   V copper=mix(v(.121f,.067f,.041f),v(.294f,.168f,.092f),leaf);
   V green=mix(v(.074f,.157f,.146f),v(.171f,.309f,.269f),leaf);
   V slate=mix(v(.061f,.074f,.087f),v(.149f,.167f,.183f),leaf);
   V clay=mix(v(.147f,.052f,.031f),v(.367f,.149f,.079f),leaf);
   base=f.seed<.36f?slate:f.seed>.93f?clay:mix(copper,green,patina);
   base=base*(1.09f-.53f*seam-.33f*ease(.53f,.78f,stain)*broad);
   gloss=.27f+.21f*leaf*(1-patina);
   return rgb(0);
 }
 if(f.mat==SPAN_DECK){
   float flags=mix(.5f,hash2(u*.61f,w*.83f),keep);
   float joint=fmaxf(line(u*.61f+.5f,.026f),line(w*.83f+.5f,.034f))*keep;
   float wet=ease(.49f,.71f,.6f*grime+.4f*stain);
   base=mix(v(.121f,.127f,.128f),v(.271f,.247f,.211f),.51f*flags+.31f*grit+.18f*f.seed);
   base=base*(1-.47f*joint-.29f*wet);
   gloss=.11f+.34f*wet;
   float pool=n.y>.5f?lampPool(x.x):.21f;
   return base*v(1.51f,.837f,.363f)*(1.62f*pool);
 }
 float key=hash2(f.seed*917,floorf(f.seed*61));
 V hue=roomColour(f.seed);
 if(f.mat==SPAN_ROOM){
   float module=mix(.5f,hash2(u*.74f+31*f.seed,w*.62f),keep);
   float shelf=line(w*1.27f+f.seed,.09f)*keep,post=line(u*.74f+31*f.seed+.5f,.05f)*keep;
   base=mix(v(.23f,.17f,.11f),v(.41f,.36f,.29f),module);gloss=.09f;
   return hue*((.51f+.19f*module)*(1-.61f*post)*(1-.37f*shelf)*(.66f+.5f*key));
 }
 float across=u*.93f+7*f.seed,up=w*.46f+3*f.seed;
 float bars=mix(.84f,1-fmaxf(line(across+.5f,.052f),line(up+.5f,.044f)),ease(.4f,.08f,px));
 float room=hash2(across*.5f,up);
 hue=mix(hue,roomColour(fract(room*7.3f)),.43f*ease(1.1f,.21f,px));
 float shift=.34f*(front?d.x:d.z),rise=.3f*d.y;
 float inside=fract(across*.5f+shift),tall=fract(up+rise);
 float furniture=.47f+.53f*ease(.31f,.45f,tall+.24f*hash2(floorf(across*.5f)+5,floorf(up)));
 float ceiling=1+1.1f*ease(.74f,.84f,tall)*ease(.97f,.9f,tall);
 float curtain=.55f+.45f*ease(.07f,.16f,inside)*ease(.95f,.84f,inside);
 float depth=mix(.72f,furniture*ceiling*curtain,ease(.31f,.06f,px));
 float lit=mix(.61f,.13f+.87f*ease(.21f,.83f,room),ease(1.1f,.21f,px));
 float awake=ease(.09f,.24f,key);
 base=v(.021f,.039f,.047f)*(.7f+.6f*stain);
 gloss=.51f*bars;
 return hue*(bars*depth*(.07f+.68f*lit*awake));
}
}
