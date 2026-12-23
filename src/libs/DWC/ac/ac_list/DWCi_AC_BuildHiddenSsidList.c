#include <nitro/types.h>
#include <w23/slots_0206fb.h>

#pragma thumb on

extern u8 data_0210c028[];
extern u8 kSsidWayport2[];
extern u8 kSsidNintendoWfc[];
u8 DWCi_AC_AddUserSsids(u8 *o);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

u8 DWCi_AC_BuildHiddenSsidList(u8 *o) {
    u8 i;
    u8 k;
    W23Slot *e = (W23Slot *)(o + 0x300);
    i = DWCi_AC_AddUserSsids(o);
    e += i;
    k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 4) {
        s32 n = 8;
        MI_CpuCopy8(data_0210c028, e->data, n);
        e->len = n;
        e->type = 6;
        i++;
        e++;
    }
    k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 7) {
        s32 n = 8;
        MI_CpuCopy8(kSsidWayport2, e->data, n);
        e->len = n;
        e->type = 9;
        i++;
        e++;
    }
    k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 8) {
        s32 n = 0xb;
        MI_CpuCopy8(kSsidNintendoWfc, e->data, n);
        e->len = n;
        e->type = 0xa;
        i++;
    }
    return i;
}

#pragma thumb reset
