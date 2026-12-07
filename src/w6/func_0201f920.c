#include <nitro/types.h>
#include <w6/slots.h>

#pragma thumb on

extern void *data_02118478;
u8 *func_0204ac08(void *, u32, s32);

void func_0201f920(UnkSlots_0201f754 *p) {
    u8 i;
    if (!p->enabled) {
        return;
    }
    for (i = 0; i < 4; i++) {
        UnkSlot_0201f754 *s = &p->slot[i];
        if (s->id != (u32)-1) {
            u8 *obj = NULL;
            if (data_02118478 != NULL) {
                obj = func_0204ac08(data_02118478, s->id, 1);
            }
            s->id = (u32)-1;
            s->val = 0;
            if (obj != NULL) {
                *(u32 *)(obj + 0x14) = s->val;
            }
        }
    }
}

#pragma thumb reset
