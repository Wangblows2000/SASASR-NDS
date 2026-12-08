#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0xc]; s32 state; s32 unk10; s32 unk14; } UnkStruct_020ad7a8;

void func_020ad468(UnkStruct_020ad7a8 *);
BOOL func_020ace64(UnkStruct_020ad7a8 *, s32, s32, s32);
BOOL func_020acf20(UnkStruct_020ad7a8 *, s32);

BOOL func_020ad7a8(UnkStruct_020ad7a8 *o, s32 reason, s32 a2) {
    if (o->state < 5) {
        if (o->unk10 != 0) {
            func_020ad468(o);
            if (!func_020ace64(o, reason, 0, 0)) return FALSE;
        } else {
            if (o->state == 4) o->unk14 = 1;
            func_020ad468(o);
        }
    } else if (o->state != 7) {
        func_020ad468(o);
        if (!func_020acf20(o, a2)) return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
