#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u8 f4[8]; } UnkEnt_0204aa80;
typedef struct {
    u8 pad[0x798];
    u32 n;
    UnkEnt_0204aa80 arr0[16];
    UnkEnt_0204aa80 arr1[16];
} UnkStruct_0204aa80;
extern u8 kScriptNil[];
void ScriptVariant_Assign(void *, void *);
void FrontEnd_DeliverEvents(UnkStruct_0204aa80 *o) {
    u32 i;
    u32 j;
    i = 0;
    for (j = 0; j < o->n; j++) {
        for (; i < 16; i++) {
            if (o->arr1[i].f0 == 0) {
                o->arr1[i].f0 = o->arr0[j].f0;
                ScriptVariant_Assign(o->arr1[i].f4, o->arr0[j].f4);
                break;
            }
        }
        o->arr0[j].f0 = 0;
        ScriptVariant_Assign(o->arr0[j].f4, kScriptNil);
    }
    o->n = 0;
}
#pragma thumb reset
