#include <nitro/types.h>
#include <w6/slots.h>

#pragma thumb on

extern void *data_02118478;
u8 *func_0204ac08(void *, u32, s32);

BOOL func_0201f754(UnkSlots_0201f754 *p, u32 id) {
    u8 i;
    for (i = 0; i < 4; i++) {
        if (id == p->slot[i].id || id == (u32)-1) {
            return FALSE;
        }
    }
    for (i = 0; i < 4; i++) {
        if (p->slot[i].id == (u32)-1) {
            u8 *obj;
            p->slot[i].id = id;
            p->slot[i].val = 0;
            obj = NULL;
            if (data_02118478 != NULL) {
                obj = func_0204ac08(data_02118478, p->slot[i].id, 1);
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
