#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1300];
    s32 f1300;
    u8 pad1304[0x30];
    u8 f1334[3];
} UnkObj_020513d8;

typedef struct {
    u32 f0;
    UnkObj_020513d8 *f4;
} UnkG_020513d8;

typedef struct {
    u8 pad0[0x14];
    u8 f14[1];
} UnkReq_020513d8;

extern UnkG_020513d8 data_021189c0;
void func_0206c650(void *, s32);

#pragma thumb on
void func_020513d8(void *unused, UnkReq_020513d8 *o)
{
    UnkObj_020513d8 *obj = data_021189c0.f4;
    if (obj != 0) {
        s32 i = obj->f1300;
        s32 v;
        if (i >= 3 || i < 0)
            v = 0;
        else
            v = obj->f1334[i];
        func_0206c650(o->f14, v);
        return;
    }
    func_0206c650(o->f14, 0);
}
#pragma thumb reset
