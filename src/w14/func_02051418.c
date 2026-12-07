#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1328];
    u32 f1328;
} UnkObj_02051418;

typedef struct {
    u32 f0;
    UnkObj_02051418 *f4;
} UnkG_02051418;

typedef struct {
    u8 pad0[0x14];
    u8 f14[1];
} UnkReq_02051418;

extern UnkG_02051418 data_021189c0;
void func_0206c650(void *, s32);

static inline BOOL All_02051418(UnkObj_02051418 *obj)
{
    u32 i;
    for (i = 0; i < 3; i++) {
        if ((obj->f1328 & (1 << i)) == 0)
            return TRUE;
    }
    return FALSE;
}

#pragma thumb on
void func_02051418(void *unused, UnkReq_02051418 *o)
{
    UnkObj_02051418 *obj = data_021189c0.f4;
    if (obj != 0) {
        func_0206c650(o->f14, All_02051418(obj) ? FALSE : TRUE);
        return;
    }
    func_0206c650(o->f14, 1);
}
#pragma thumb reset
