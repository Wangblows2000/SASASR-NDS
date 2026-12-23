#include <nitro/types.h>
typedef struct { u8 pad[0x2c]; s32 a; s32 b; } UnkStruct_020cc334_sub;
typedef struct { u8 pad[0x28]; UnkStruct_020cc334_sub s; } UnkStruct_020cc334;
#pragma thumb on
void FS_SetArchiveProc(UnkStruct_020cc334 *o, s32 a, s32 b) {
    UnkStruct_020cc334_sub *s = &o->s;
    if (b == 0) {
        a = 0;
    } else if (a == 0) {
        b = 0;
    }
    s->a = a;
    s->b = b;
}
#pragma thumb reset
