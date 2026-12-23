#include <nitro/types.h>
typedef struct { s32 a; s32 b; } UnkPair_020c77f0;
typedef struct { u8 pad[0x7c]; UnkPair_020c77f0 v; } UnkStruct_020c77f0;
extern UnkStruct_020c77f0 *sCurrent;
#pragma thumb on
void SndArc_GetFileID(UnkPair_020c77f0 *out) {
    *out = sCurrent->v;
}
#pragma thumb reset
