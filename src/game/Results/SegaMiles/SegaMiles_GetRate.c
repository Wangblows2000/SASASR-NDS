#include <nitro/types.h>

#pragma thumb on
s32 SegaMiles_GetRate(u32 h) {
    switch (h) {
    case 0xa36d42b8:
        return 10;
    case 0x1c0eaf2a:
        return 1000;
    case 0x9e5da59f:
        return 100;
    case 0x9268bb0c:
        return 10;
    case 0x36b4a272:
        return 1000;
    case 0x6bb70469:
        return 100;
    case 0xccebb014:
        return 10;
    case 0x81642969:
        return 2000;
    case 0xcbfb3c04:
        return 10;
    case 0x340ccb3c:
        return 1000;
    case 0x7cbe9d94:
        return 1000;
    case 0x95415fe2:
        return 10;
    case 0x1acfd45b:
        return 1000;
    case 0xdcedabee:
        return 100;
    default:
        return 1;
    }
}
#pragma thumb reset
