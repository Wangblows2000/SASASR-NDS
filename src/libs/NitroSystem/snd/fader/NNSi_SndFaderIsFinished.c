#include <nitro/types.h>
typedef struct { u8 pad[8]; s32 cur; s32 max; } UnkStruct_020c9438;
#pragma thumb on
BOOL NNSi_SndFaderIsFinished(UnkStruct_020c9438 *o) {
    if (o->cur >= o->max) {
        return TRUE;
    }
    return FALSE;
}
#pragma thumb reset
