#include <nitro/types.h>

typedef struct {
    u8 pad0[0x7c];
    s32 f7c;
} UnkStruct_0205996c;

#pragma thumb on
s32 iSAL1_Streamer_Close(UnkStruct_0205996c *o) {
    switch (o->f7c) {
    case 0:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        return 0x16;
    case 1:
    case 2:
    case 5:
        break;
    }
    return 0;
}
#pragma thumb reset
