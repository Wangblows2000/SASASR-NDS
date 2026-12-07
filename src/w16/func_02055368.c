#include <nitro/types.h>
#include "w15/var.h"

#pragma thumb on

typedef struct UnkArg_02055368 {
    u8 pad0[0xc];
    s32 *val;      /* 0x0c */
    s32 count;     /* 0x10 */
    u8 f14[4];     /* 0x14 */
} UnkArg_02055368;

typedef struct UnkItem_02055368 {
    s32 f0;
} UnkItem_02055368;

typedef struct UnkSub_02055368 {
    u8 pad0[4];
    UnkItem_02055368 *item; /* 0x04 */
} UnkSub_02055368;

typedef struct UnkObj_02055368 {
    u8 pad0[0x24];
    s32 state;     /* 0x24 */
    UnkSub_02055368 *sub; /* 0x28 */
} UnkObj_02055368;

extern UnkVar_w15 data_0210afd8;
BOOL func_0204b360(u32 key, UnkVar_w15 *v);
void func_0206c650(void *p, s32 v);

void func_02055368(UnkObj_02055368 *o, UnkArg_02055368 *p1) {
    UnkVar_w15 t;
    t.a = 0;
    t.b = 0;
    if (func_0204b360(o->sub->item->f0, &t)) {
        func_0206c61c(p1->f14, &t);
    } else if (p1->count > 0 && p1->val[0] == 1) {
        o->state = 2;
        func_0206c650(p1->f14, 0);
    } else {
        func_0206c61c(p1->f14, &data_0210afd8);
    }
    func_0206c784(&t);
}

#pragma thumb reset
