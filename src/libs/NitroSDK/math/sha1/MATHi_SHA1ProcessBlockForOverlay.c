#include <nitro/types.h>
typedef struct { u8 pad[0x18]; u32 a; u8 pad2[0x1c]; u32 b; } UnkStruct_020d06d8_sub;
typedef struct { u8 pad[0x14]; UnkStruct_020d06d8_sub s; } UnkStruct_020d06d8;
void DGTi_hash2_arm4_small(UnkStruct_020d06d8 *o);
#pragma thumb on
void MATHi_SHA1ProcessBlockForOverlay(UnkStruct_020d06d8 *o) {
    u32 a;
    u32 b;
    UnkStruct_020d06d8_sub *s;
    s = &o->s;
    a = s->a;
    b = s->b;
    s->a = 0;
    s->b = 0;
    DGTi_hash2_arm4_small(o);
    s->a = a;
    s->b = b;
}
#pragma thumb reset
