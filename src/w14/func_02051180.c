#include <nitro/types.h>

typedef struct {
    u8 pad0[0x10];
    u8 f10[1];
} UnkReq_02051180;

extern u8 *data_027e0064;
BOOL func_02015054(void *, u32, void *);
void func_0206c650(void *, s32);

static inline BOOL Has_02051180(u8 i)
{
    u8 *q;
    if (i >= 0x18)
        return FALSE;
    q = data_027e0064 + 0x126;
    if (q == 0)
        return FALSE;
    if (func_02015054(data_027e0064 + 0x174, i, q + 0x48))
        return TRUE;
    return FALSE;
}

#pragma thumb on
void func_02051180(void *unused, u8 *o)
{
    u8 i;
    u8 n = 0;
    for (i = 0; i < 0x18; i++) {
        if (Has_02051180(i))
            n++;
    }
    func_0206c650(o + 0x14, n);
}
#pragma thumb reset
