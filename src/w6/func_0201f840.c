#include <nitro/types.h>
#include <w6/slots.h>

#pragma thumb on

extern void *data_02118478;
u8 *func_0204ac08(void *, u32, s32);

BOOL func_0201f840(UnkSlots_0201f754 *p, u32 id, u32 val) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if (id == p->slot[i].id) {
            u8 *obj;
            p->slot[i].val = val;
            obj = NULL;
            if (data_02118478 != NULL) {
                obj = func_0204ac08(data_02118478, id, 1);
            }
            if (obj != NULL) {
                *(u32 *)(obj + 0x14) = p->slot[i].val;
            }
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
