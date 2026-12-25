#pragma once
#include "cavern_layout.h"

namespace cavern {
constexpr float wellDeep=330;
constexpr int buttresses=16,wellBays=72,wellSectors=24;
struct Post{float turn,half,deep;};
TABLE Post posts[buttresses]={
 {0.0331f,6.1f,13.9f},{0.0892f,3.9f,11.7f},{0.1636f,5.3f,14.1f},{0.2104f,3.7f,17.4f},
 {0.2918f,5.3f,13.6f},{0.3427f,6.0f,17.6f},{0.4007f,6.1f,12.4f},{0.4707f,4.5f,18.0f},
 {0.5422f,6.1f,13.0f},{0.5900f,4.5f,14.6f},{0.6625f,5.8f,14.1f},{0.7079f,5.4f,11.9f},
 {0.7851f,3.9f,13.5f},{0.8455f,3.7f,13.6f},{0.9015f,5.4f,14.5f},{0.9599f,5.7f,14.6f}};
ONCE float galleryReach(int storey,int sector){
 float key=rnd(U(storey+40)*977u+U((sector+wellSectors)%wellSectors)*131u);
 return key<.17f?2.5f:key<.8f?9+13*key:22+62*(key-.8f);
}
}
