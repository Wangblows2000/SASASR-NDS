#include <nitro/types.h>
#pragma thumb on
typedef struct { u32 f0; } UnkEnt_0204b7a8;
extern UnkEnt_0204b7a8 *data_021184d8[];
BOOL func_0204b7a8(u32 key) {
    s32 i;
    for (i = 0; i < 6; i++) {
        if (key == data_021184d8[i]->f0) {
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
