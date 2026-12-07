#include <w12/wlent.h>

#pragma thumb on

BOOL func_02045724(UnkStruct_wlents *o, u32 *idx, void *buf, u32 *out4, u8 *outA, u8 *outB) {
    BOOL ret = FALSE;
    u32 lock = func_020d83fc();
    u32 i = *idx + 1;
    UnkStruct_wlent *e;
    if (i < o->count) {
        *idx = i;
        e = o->ents[i];
        func_020d5104(e->data58, buf, 0x70);
        *out4 = e->unk4;
        *outA = !(e->flags53 & 1);
        *outB = (e->flags53 & 2) ? 1 : 0;
        ret = TRUE;
    }
    func_020d8410(lock);
    return ret;
}

#pragma thumb reset
