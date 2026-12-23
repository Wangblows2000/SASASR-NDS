// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 key;
    u8 pad4[0xc];
} UnkStruct_02061370_Ent;

typedef struct UnkStruct_02061370 {
    struct UnkStruct_02061370 *next;
    u32 f4;
    s32 count;
    UnkStruct_02061370_Ent ent[1];
} UnkStruct_02061370;

#pragma thumb on
UnkStruct_02061370_Ent *UiObjectDefList_FindDef(UnkStruct_02061370 *b, u32 key) {
    while ((b = b->next) != NULL) {
        UnkStruct_02061370_Ent *e = b->ent;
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
