#include <nitro/types.h>

typedef struct {
    u8 pad0[0x1300];
    s32 f1300;
} UnkObj_02051358;

typedef struct {
    u32 f0;
    UnkObj_02051358 *f4;
} UnkG_02051358;

typedef struct {
    u8 pad0[0x14];
    u8 f14[8];
} UnkReq_02051358;

extern UnkG_02051358 data_021189c0;
s32 func_0204e3c0(UnkObj_02051358 *obj);
void func_0206c650(void *out, s32 v);

static inline s32 Update_02051358(UnkObj_02051358 *obj) {
    obj->f1300 = func_0204e3c0(obj);
    return obj->f1300;
}

#pragma opt_propagation off
#pragma thumb on

void func_02051358(void *unused, UnkReq_02051358 *o) {
    UnkObj_02051358 *obj = data_021189c0.f4;
    if (obj != 0) {
        func_0206c650(o->f14, Update_02051358(obj));
        return;
    }
    func_0206c650(o->f14, 0);
}

#pragma thumb reset
#pragma opt_propagation reset
