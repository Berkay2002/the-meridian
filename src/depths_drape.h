#pragma once
#include "mesh.h"
#include <algorithm>
#include <array>
#include <functional>

namespace depths::drape {
struct Solid{V a,b;float r,q;};
struct Bone{V a,b,lean;float r;};
using Bones=std::vector<Bone>;
struct Span{V o,x,y,z;};
inline Span span(const Bone& b){
 V y=unit(b.b-b.a),x=unit(cross(y,b.lean));
 return {b.a,x,y,cross(x,y)};
}
inline float beside(V p,V a,V b){
 V q=b-a;
 return sat(dot(p-a,q)/fmaxf(1e-9f,dot(q,q)));
}
struct Weave{
 int across=0,down=0;
 bool ring=true;
 std::vector<V> at;
 int columns()const{return ring?across:across+1;}
 int id(int j,int i)const{return j*columns()+(ring?(i%across+across)%across:std::clamp(i,0,across));}
 V sample(float s,float u)const{
   float a=ring?(s-floorf(s))*across:sat(s)*across,b=sat(u)*down;
   int i=std::min(across-1,int(a)),j=std::min(down-1,int(b));
   float x=a-i,y=b-j;
   return mix(mix(at[id(j,i)],at[id(j,i+1)],x),mix(at[id(j+1,i)],at[id(j+1,i+1)],x),y);
 }
 V normal(int j,int i)const{
   V side=at[id(j,i+1)]-at[id(j,i-1)],fall=at[id(std::min(down,j+1),i)]-at[id(std::max(0,j-1),i)];
   return unit(cross(fall,side));
 }
};
struct Pattern{
 int across=64,down=32;
 bool ring=true;
 float length=.4f;
 std::function<float(float)> width;
 std::function<V(float,float)> start;
 std::function<float(float,float)> held=[](float,float u){return u<=0?1.f:0.f;};
 std::function<float(float)> share=[](float){return 1.f;};
 std::vector<Solid> body;
 const Weave* under=nullptr;
 float gap=.006f,bend=.25f,grip=.6f;
 float belt=-1,cinch=.006f,floor=-1;
 int steps=90,passes=10;
};
class Under{
 const Weave* cloth;
 std::vector<V> out;
 std::vector<int> first,next;
 static constexpr float cell=.03f;
 static constexpr int buckets=4096;
 static int key(int x,int y,int z){return int(U(x*73856093)^U(y*19349663)^U(z*83492791))&(buckets-1);}
 static int cut(float a){return int(floorf(a/cell));}
public:
 explicit Under(const Weave* w):cloth(w){
   if(!w)return;
   first.assign(buckets,-1);next.assign(w->at.size(),-1);out.resize(w->at.size());
   for(int j=0;j<=w->down;j++)for(int i=0;i<w->columns();i++){
     int k=w->id(j,i);V p=w->at[k];
     out[k]=w->normal(j,i);
     int h=key(cut(p.x),cut(p.y),cut(p.z));
     next[k]=first[h];first[h]=k;
   }
 }
 bool keep(V& p,float gap)const{
   if(!cloth)return false;
   int found=-1;float best=cell*cell;
   int x=cut(p.x),y=cut(p.y),z=cut(p.z);
   for(int a=-1;a<=1;a++)for(int b=-1;b<=1;b++)for(int c=-1;c<=1;c++)
     for(int k=first[key(x+a,y+b,z+c)];k>=0;k=next[k]){
       V q=p-cloth->at[k];float d=dot(q,q);
       if(d<best){best=d;found=k;}
     }
   if(found<0)return false;
   float lift=dot(p-cloth->at[found],out[found]);
   if(lift>=gap)return false;
   p=p+out[found]*(gap-lift);
   return true;
 }
};
constexpr float yielding=.7f;
inline bool outside(V& p,const std::vector<Solid>& body,float gap,float core=0){
 bool met=false;
 for(const Solid& s:body){
   float w=beside(p,s.a,s.b),r=mix(s.r,s.q,w)+gap;
   V q=p-mix(s.a,s.b,w);
   float d=dot(q,q);
   if(d>=r*r||d<1e-12f)continue;
   float push=r/sqrtf(d)-1;
   if(core>0)push*=ease(0,core*r,sqrtf(d));
   p=p+q*push;met=true;
 }
 return met;
}
inline float clear(V p,const std::vector<Solid>& body){
 float best=1e9f;
 for(const Solid& s:body){
   float w=beside(p,s.a,s.b);
   best=fminf(best,len(p-mix(s.a,s.b,w))-mix(s.r,s.q,w));
 }
 return best;
}
inline void hang(Weave& cloth,const Pattern& g,int steps){
 struct Tie{int a,b;float rest,strength;};
 std::vector<Tie> ties;
 const int n=cloth.columns();
 const float drop=g.length/cloth.down;
 auto wide=[&](float j){return g.width(j/cloth.down)/cloth.across;};
 auto tie=[&](int j,int i,int dj,int di,float strength){
   if(j+dj>cloth.down||(!cloth.ring&&(i+di<0||i+di>cloth.across)))return;
   ties.push_back({cloth.id(j,i),cloth.id(j+dj,i+di),hypotf(drop*dj*g.share((i+.5f*di)/cloth.across),wide(j+.5f*dj)*di),strength});
 };
 for(int j=0;j<=cloth.down;j++)for(int i=0;i<n;i++){
   tie(j,i,1,0,1);tie(j,i,0,1,1);tie(j,i,1,1,.5f);tie(j,i,1,-1,.5f);
   tie(j,i,2,0,g.bend);tie(j,i,0,2,g.bend);
 }
 std::vector<float> heavy(cloth.at.size());
 std::vector<V> last=cloth.at;
 for(int j=0;j<=cloth.down;j++)for(int i=0;i<n;i++)heavy[cloth.id(j,i)]=1-sat(g.held(float(i)/cloth.across,float(j)/cloth.down));
 Under under(g.under);
 const V pull=Y*-.0021f;
 const int waist=g.belt<0?-1:int(g.belt*cloth.down+.5f);
 for(int step=0;step<steps;step++){
   float calm=ease(steps*.55f,float(steps),float(step));
   for(size_t k=0;k<cloth.at.size();k++){
     if(heavy[k]<=0)continue;
     V p=cloth.at[k],move=(p-last[k])*mix(.965f,.82f,calm);
     float pace=len(move);
     if(pace>.011f)move=move*(.011f/pace);
     last[k]=p;
     cloth.at[k]=p+(move+pull)*heavy[k];
   }
   for(int pass=0;pass<g.passes;pass++){
     for(const Tie& t:ties){
       float w=heavy[t.a]+heavy[t.b];
       if(w<=0)continue;
       V q=cloth.at[t.b]-cloth.at[t.a];
       float d=len(q);
       if(d<1e-9f)continue;
       V fix=q*((d-t.rest)/(d*w)*t.strength);
       cloth.at[t.a]=cloth.at[t.a]+fix*heavy[t.a];
       cloth.at[t.b]=cloth.at[t.b]-fix*heavy[t.b];
     }
     if(pass%3!=2&&pass!=g.passes-1)continue;
     for(size_t k=0;k<cloth.at.size();k++){
       if(heavy[k]<=0)continue;
       V& p=cloth.at[k];
       if(outside(p,g.body,g.gap))last[k]=mix(last[k],p,g.grip);
       if(under.keep(p,g.gap))last[k]=mix(last[k],p,.8f*g.grip);
       if(p.y<g.floor){p.y=g.floor;last[k]=mix(last[k],p,.9f);}
     }
     if(waist>=0)for(int j=waist;j<=waist+1;j++)for(int i=0;i<n;i++){
       V& p=cloth.at[cloth.id(j,i)];
       float off=clear(p,g.body)-g.cinch;
       if(off<=0)continue;
       constexpr float e=.002f;
       float o=clear(p,g.body);
       V in=v(clear(p+X*e,g.body)-o,0,clear(p+Z*e,g.body)-o);
       p=p-unit(in)*(off*.7f);
     }
   }
 }
}
inline Weave settle(const Pattern& g){
 Weave rough;rough.ring=g.ring;rough.across=g.across/2;rough.down=g.down/2;
 rough.at.resize(size_t(rough.columns())*(rough.down+1));
 for(int j=0;j<=rough.down;j++)for(int i=0;i<rough.columns();i++)
   rough.at[rough.id(j,i)]=g.start(float(i)/rough.across,float(j)/rough.down);
 hang(rough,g,g.steps);
 Weave fine;fine.ring=g.ring;fine.across=g.across;fine.down=g.down;
 fine.at.resize(size_t(fine.columns())*(fine.down+1));
 for(int j=0;j<=fine.down;j++)for(int i=0;i<fine.columns();i++)
   fine.at[fine.id(j,i)]=rough.sample(float(i)/fine.across,float(j)/fine.down);
 hang(fine,g,g.steps/2);
 return fine;
}
struct Garment{
 Weave cloth;
 struct Hold{std::array<int,3> bone;std::array<float,3> share;};
 std::vector<Hold> hold;
 std::vector<std::array<V,3>> place;
 Garment()=default;
 Garment(Weave w,const Bones& bind):cloth(std::move(w)){
   std::vector<Span> frames;
   for(const Bone& b:bind)frames.push_back(span(b));
   for(V p:cloth.at){
     std::vector<std::pair<float,int>> order;
     for(int k=0;k<int(bind.size());k++){
       const Bone& b=bind[k];
       float d=fmaxf(.004f,len(p-mix(b.a,b.b,beside(p,b.a,b.b)))-.6f*b.r);
       order.push_back({1/(d*d*d),k});
     }
     std::sort(order.begin(),order.end(),[](auto a,auto b){return a.first!=b.first?a.first>b.first:a.second<b.second;});
     Hold h{};std::array<V,3> q{};float sum=0;
     for(int k=0;k<3;k++){
       int which=std::min(k,int(order.size())-1);
       h.bone[k]=order[which].second;h.share[k]=k<int(order.size())?order[which].first:0;sum+=h.share[k];
       const Span& f=frames[h.bone[k]];V r=p-f.o;
       q[k]=v(dot(r,f.x),dot(r,f.y),dot(r,f.z));
     }
     for(float& s:h.share)s/=sum;
     hold.push_back(h);place.push_back(q);
   }
 }
 Weave worn(const Bones& now)const{
   std::vector<Span> frames;
   for(const Bone& b:now)frames.push_back(span(b));
   Weave w=cloth;
   for(size_t i=0;i<w.at.size();i++){
     V p=rgb(0);
     for(int k=0;k<3;k++){
       const Span& f=frames[hold[i].bone[k]];V q=place[i][k];
       p=p+(f.o+f.x*q.x+f.y*q.y+f.z*q.z)*hold[i].share[k];
     }
     w.at[i]=p;
   }
   for(int pass=0;pass<8;pass++)for(int j=0;j<=w.down;j++)for(int i=0;i<w.columns();i++)for(int step:{0,1}){
     if(step?j==w.down:!w.ring&&i==w.across)continue;
     int a=w.id(j,i),b=step?w.id(j+1,i):w.id(j,i+1);
     V q=w.at[b]-w.at[a];
     float d=len(q),most=1.2f*len(cloth.at[b]-cloth.at[a])+.002f;
     if(d<=most)continue;
     float held=j==0?0.f:.5f;
     V fix=q*((d-most)/d);
     w.at[a]=w.at[a]+fix*held;w.at[b]=w.at[b]-fix*(step?1-held:held);
   }
   return w;
 }
};
}
