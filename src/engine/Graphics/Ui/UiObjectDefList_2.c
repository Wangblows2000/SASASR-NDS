#include <nitro/types.h>
#include "engine/Graphics/Ui/UiObjectDefList.h"

#pragma thumb on

void UiObjectDefList_RemoveBlock(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0x4);
    s32 t1 = *(u32 *)p1;
    if (t0 != 0) {
        *(u32 *)t0 = t1;
    } else {
        *(u32 *)p0 = t1;
    }
    s32 t2 = *(u32 *)p1;
    if (t2 != 0) {
        *(u32 *)((u8 *)t2 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    } else {
        *(u32 *)((u8 *)p0 + 0x4) = *(u32 *)((u8 *)p1 + 0x4);
    }
    *(u32 *)p1 = 0;
    *(u32 *)((u8 *)p1 + 0x4) = 0;
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma thumb on
UiObjectDef *UiObjectDefList_FindDef(UiObjectDefBlock *b, u32 key) {
    while ((b = b->next) != NULL) {
        UiObjectDef *e = b->defs;
        if (b->count > 0) {
            s32 hi;
            s32 lo;
            lo = 0;
            hi = b->count - 1;
            while (lo <= hi) {
                s32 mid = lo + (hi - lo) / 2;
                u32 k = e[mid].key;
                if (k < key) {
                    lo = mid + 1;
                } else if (key < k) {
                    hi = mid - 1;
                } else {
                    return &e[mid];
                }
            }
        }
    }
    return NULL;
}
#pragma thumb reset
#pragma optimize_for_size reset

