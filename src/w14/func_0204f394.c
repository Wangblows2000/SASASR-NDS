#include <nitro/types.h>

extern s8 data_021189e8[];
extern void func_020d50b8(u32 v, void *dst, u32 size);

#pragma thumb on
s8 *func_0204f394(const u16 *s)
{
    s8 *p = data_021189e8;
    func_020d50b8(0, p, 0x20);
    do {
        *p = *s++;
    } while (*p++ != 0);
    *p = 0;
    return data_021189e8;
}
#pragma thumb reset
