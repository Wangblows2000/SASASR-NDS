#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[0x3c]; u8 b0 : 1; } UnkStruct_020241c8;
void NetEliminatorMode_WriteRacerState(void *p0, UnkStruct_020241c8 *p1, u8 *p2) {
    p1->b0 = p2[0xace];
}
#pragma thumb reset
