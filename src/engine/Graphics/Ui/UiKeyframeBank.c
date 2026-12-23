#include <nitro/types.h>
#include "engine/Graphics/Ui/UiKeyframeBank.h"
#include "engine/Graphics/Ui/UiKeyframeTrack.h"

#pragma thumb on

void UiKeyframeBank_ctor(u8 *p0) {
    *(u32 *)((u8 *)p0 + 0x4) = 0;
}

void UiKeyframeBank_dtor(u8 *p0) {
    if (*(u32 *)((u8 *)p0 + 0x4) != 0) {
        *(u32 *)p0 = 0;
        *(u32 *)((u8 *)p0 + 0x4) = 0;
    }
}

void UiKeyframeBank_SetBlock(u8 *p0, u8 *p1) {
    *(u32 *)((u8 *)p0 + 0x4) = (u32)((u8 *)p1 + 0x4);
    *(u32 *)p0 = *(u32 *)p1;
}

void UiKeyframeBank_RemoveBlock(void) {
}

#pragma thumb reset

#pragma optimize_for_size on
#pragma optimization_level 3
#pragma thumb on
#pragma opt_loop_invariants off
/* Binary search in a table sorted by key. */
UiKeyframeTrack *UiKeyframeBank_FindTrack(UiKeyframeBank *a, u32 key) {
    s32 hi, lo, mid;
    s32 n = a->count;

    if (n > 0) {
        lo = 0;
        hi = n - 1;
        while (lo <= hi) {
            mid = lo + (hi - lo) / 2;
            if (key > a->tracks[mid].key) {
                lo = mid + 1;
            } else if (key < a->tracks[mid].key) {
                hi = mid - 1;
            } else {
                return &a->tracks[mid];
            }
        }
    }
    return 0;
}
#pragma opt_loop_invariants reset
#pragma thumb reset
#pragma optimize_for_size reset
#pragma optimization_level reset

