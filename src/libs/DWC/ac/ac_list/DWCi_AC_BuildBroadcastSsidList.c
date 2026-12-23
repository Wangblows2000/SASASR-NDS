#include <nitro/types.h>
#include <w23/slots_0206fb.h>

#pragma thumb on

extern u8 kSsidFreespot[];
u8 DWCi_AC_AddUserSsids(u8 *o);
void MI_CpuCopy8(const void *src, void *dst, u32 n);

u8 DWCi_AC_BuildBroadcastSsidList(u8 *o) {
    u8 i;
    u8 k;
    W23Slot *e = (W23Slot *)(o + 0x300);
    i = DWCi_AC_AddUserSsids(o);
    e += i;
    k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 6) {
        s32 n = 8;
        MI_CpuCopy8(kSsidFreespot, e->data, n);
        e->len = n;
        e->type = n;
        i++;
    }
    return i;
}

#pragma thumb reset
