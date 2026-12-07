#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    s32 *fc;
    s32 f10;
    u8 f14[1];
} UnkReq_02051a08;

extern u8 *data_027e0064;
BOOL func_02015054(void *, u32, void *);
void func_0206c650(void *, s32);

static inline BOOL Has_02051a08(u8 i)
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
void func_02051a08(void *unused, UnkReq_02051a08 *o)
{
    s32 want = o->fc[0];
    s32 n = 0;
    u8 i;
    for (i = 0; i < 0x18; i++) {
        if (Has_02051a08(i)) {
            if (n == want) {
                func_0206c650(o->f14, i);
                return;
            }
            n++;
        }
    }
    func_0206c650(o->f14, -1);
}
#pragma thumb reset
