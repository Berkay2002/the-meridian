#pragma once
#include "compact.h"
#include "cavern_layout.h"
#include "depths_layout.h"

namespace depths {
struct Streamer{float x,z,foot,high,wide,swell,lean,thick,pale,ember;};
constexpr int cascades=3,streamers=7;
FN constexpr Streamer fuming(const cavern::Stack& s,float high,float thick,float ember){
 return {cavern::mouthX(s),cavern::mouthZ(s),cavern::mouthY(s),high,cavern::mouthR(s)+.3f,6.5f,-.12f,thick,.1f,ember};
}
TABLE Streamer streamer[streamers]={
 {-353.5f,607.4f,-584,491,3.6f,3,0,2.2f,.65f,0},{-365,463,-634,541,2.8f,3,0,2.2f,.65f,0},{-261.4f,701.6f,-632,539,2.3f,3,0,2.2f,.65f,0},
 fuming(cavern::bandedStack,204,2.6f,.3f),fuming(cavern::wideStack,94,1.3f,.2f),
 {-230,474,-590,190,3.4f,3.6f,-.07f,1.1f,.42f,.02f},{120.6f,152.4f,-590,190,8,2.4f,-.1f,1.3f,.42f,.02f}};
SHARED float dropped(float h){return h<92?sqrtf(h/4.9f):4.333f+(h-92)/42.5f;}
FN float girth(const Streamer& a,float up){return a.wide*(1+a.swell*(a.lean<0?sqrtf(up*sqrtf(up)):up*(sqrtf(up)+.4f)));}
}
