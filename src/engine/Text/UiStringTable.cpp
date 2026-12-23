// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Text/UiStringTable.h"

#pragma thumb on

void UiStringTable_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
}

void UiStringTable_dtor(void) {
}

void UiStringTable_AddBlock(u8 *p0, u8 *p1) {
    s32 t0 = *(u32 *)p0;
    if (t0 == 0) {
        *(u32 *)p0 = (u32)p1;
        *(u32 *)((u8 *)p0 + 0x4) = (u32)p1;
        *(u32 *)p1 = 0;
        *(u32 *)((u8 *)p1 + 0x4) = 0;
        return;
    }
    *(u32 *)p1 = t0;
    *(u32 *)((u8 *)p1 + 0x4) = 0;
    *(u32 *)((u8 *)*(u32 *)p0 + 0x4) = (u32)p1;
    *(u32 *)p0 = (u32)p1;
}

void UiStringTable_RemoveBlock(u8 *p0, u8 *p1) {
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
extern "C" u32 UiStringTable_FindString(UnkStruct_020661f4 *n, u32 key) {
    while ((n = n->next) != 0) {
        UnkEnt_020661f4 *e = n->ents;
        if (n->count > 0) {
            s32 hi, lo;
            lo = 0;
            hi = n->count - 1;
            while (lo <= hi) {
                s32 mid = lo + (hi - lo) / 2;
                u32 k = e[mid].key;
                if (k < key) {
                    lo = mid + 1;
                } else if (key < k) {
                    hi = mid - 1;
                } else {
                    return e[mid].val;
                }
            }
        }
    }
    return 0;
}
#pragma thumb reset
#pragma optimize_for_size reset

