// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
typedef struct { u32 key; u8 pad4[0x2c]; } UnkEnt_020675b8;
typedef struct UnkStruct_020675b8 {
    struct UnkStruct_020675b8 *next;
    u32 unk4;
    s32 count;
    UnkEnt_020675b8 ents[1];
} UnkStruct_020675b8;
#pragma thumb on
extern "C" UnkEnt_020675b8 *UiTextureList_FindTexture(UnkStruct_020675b8 *h, u32 key) {
    UnkStruct_020675b8 *n;
    for (n = h->next; n != 0; n = n->next) {
        UnkEnt_020675b8 *e = n->ents;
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
                    return &e[mid];
                }
            }
        }
    }
    return 0;
}
#pragma thumb reset
