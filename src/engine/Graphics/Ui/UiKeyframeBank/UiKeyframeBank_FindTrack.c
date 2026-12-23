// flags: -O3,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 key;
    u8 pad4[0x10];
} UnkEnt_02062eec;

typedef struct {
    s32 n;
    UnkEnt_02062eec *tab;
} UnkArr_02062eec;

#pragma thumb on
#pragma opt_loop_invariants off
/* Binary search in a table sorted by key. */
UnkEnt_02062eec *UiKeyframeBank_FindTrack(UnkArr_02062eec *a, u32 key) {
    s32 hi, lo, mid;
    s32 n = a->n;

    if (n > 0) {
        lo = 0;
        hi = n - 1;
        while (lo <= hi) {
            mid = lo + (hi - lo) / 2;
            if (key > a->tab[mid].key) {
                lo = mid + 1;
            } else if (key < a->tab[mid].key) {
                hi = mid - 1;
            } else {
                return &a->tab[mid];
            }
        }
    }
    return 0;
}
#pragma opt_loop_invariants reset
#pragma thumb reset
