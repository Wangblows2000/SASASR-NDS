// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99 -Cpp_exceptions off
#include <nitro/types.h>

typedef struct {
    u32 key;
    u8 pad4[0x64 - 4];
} UnkStruct_func_020627ec_Ent;

typedef struct {
    u32 f0;
    UnkStruct_func_020627ec_Ent *ent;
    u16 count;
} UnkStruct_func_020627ec;

#pragma thumb on
UnkStruct_func_020627ec_Ent *UiKeyframeTrack_FindParticleKeyframe(const UnkStruct_func_020627ec *t, u32 key) {
    u32 i;
    for (i = 0; i < t->count; i++) {
        if (key == t->ent[i].key) {
            return &t->ent[i];
        }
    }
    return NULL;
}
#pragma thumb reset
