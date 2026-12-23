#include <nitro/types.h>
typedef struct {
    u32 f0;
    u32 f4;
} UnkEnt_0206b450;
typedef struct {
    s32 count;
    UnkEnt_0206b450 ents[1];
} UnkHdr_0206b450;
typedef struct {
    u8 pad0[0x18];
    u32 f18;
    u8 pad1c[0x1c];
    u32 f38;
} UnkObj_0206b450;
void ScriptVariant_Relocate(UnkEnt_0206b450 *e);
#pragma thumb on
void ScriptProgram_Relocate(UnkObj_0206b450 *o) {
    if (o->f38 == 0) {
        UnkHdr_0206b450 *h = (UnkHdr_0206b450 *)((u8 *)o + o->f18);
        s32 i;
        for (i = 0; i < h->count; i++) {
            ScriptVariant_Relocate(&h->ents[i]);
        }
        o->f38 = 1;
    }
}
#pragma thumb reset
