#include <nitro/types.h>

extern u8 data_02118bd4[];
extern s8 data_021189c8[];
extern BOOL func_02061370(void *a);
extern void func_020d50b8(u32 v, void *dst, u32 size);
extern s8 func_0204f2d4(u32 c, BOOL flag);

#pragma thumb on
s8 *func_0204f354(const u16 *s)
{
    BOOL flag = func_02061370(data_02118bd4);
    s8 *p = data_021189c8;
    func_020d50b8(0, p, 0x20);
    do {
        *p = func_0204f2d4(*s++, flag);
    } while (*p++ != 0);
    *p = 0;
    return data_021189c8;
}
#pragma thumb reset
