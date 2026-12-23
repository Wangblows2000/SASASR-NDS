#include <nitro/types.h>
typedef struct { u8 pad[0x24]; u32 flags; } UnkStruct_020c4324;
#pragma thumb on
BOOL NNS_G2dIsRndCoreFlipH(UnkStruct_020c4324 *p) {
    return (p->flags & 1) ? TRUE : FALSE;
}
#pragma thumb reset
