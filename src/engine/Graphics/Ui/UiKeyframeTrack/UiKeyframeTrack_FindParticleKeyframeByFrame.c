// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 f0;
    u32 key;
    u8 pad8[0x64 - 8];
} UnkStruct_func_02062834_Ent;

typedef struct {
    u32 f0;
    UnkStruct_func_02062834_Ent *ent;
    u16 count;
} UnkStruct_func_02062834;

#pragma thumb on
UnkStruct_func_02062834_Ent *UiKeyframeTrack_FindParticleKeyframeByFrame(const UnkStruct_func_02062834 *t, u32 key) {
    u32 lo;
    u32 hi;
    lo = 0;
    hi = t->count;
    while (lo <= hi) {
        u32 mid = (lo + hi) >> 1;
        if (key > t->ent[mid].key) {
            lo = mid + 1;
        } else if (key < t->ent[mid].key) {
            hi = mid - 1;
        } else {
            return &t->ent[mid];
        }
    }
    return NULL;
}
#pragma thumb reset
