#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; u32 f4[2]; } UnkEnt_0204ac08;
typedef struct {
    u8 pad[0x920];
    UnkEnt_0204ac08 ents[4];
} UnkStruct_0204ac08;
u32 FrontEnd_GetPlayerData(UnkStruct_0204ac08 *o, u32 i, u32 j) {
    if (i < 4 && j < 2) {
        return o->ents[i].f4[j];
    }
    return 0;
}
#pragma thumb reset
