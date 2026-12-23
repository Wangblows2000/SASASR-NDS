// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct { u32 key; u32 val; } UnkEnt_020661f4;
typedef struct UnkStruct_020661f4 {
    struct UnkStruct_020661f4 *next;
    u32 unk4;
    s32 count;
    UnkEnt_020661f4 ents[1];
} UnkStruct_020661f4;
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
