#pragma once
#include "shared.h"

namespace wayfinding {
FN U letter(int code){
 switch(code){
    case 0:return 0x274f472eu;
    case 1:return 0x0e4ad5c4u;
    case 2:return 0x3d10fa1bu;
    case 3:return 0x0c297a1fu;
    case 4:return 0x30a57d06u;
    case 5:return 0x1d18de94u;
    case 6:return 0x329d3159u;
    case 7:return 0x1f4bd62eu;
    case 8:return 0x3f18f621u;
    case 9:return 0x1d0b909fu;
    case 10:return 0x3c18ce0fu;
    case 11:return 0x3d4a5e38u;
    case 12:return 0x1c421184u;
    case 13:return 0x1d18fa0eu;
    case 14:return 0x1d18ba2eu;
    case 15:return 0x3e82083eu;
 }
 return 0;
}
}
