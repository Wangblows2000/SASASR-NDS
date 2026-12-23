#include <nitro/types.h>
typedef struct { s32 a; volatile s32 busy; } UnkStruct_02126368;
extern UnkStruct_02126368 NNS_G3dGeBuffer;
#pragma thumb on
void NNS_G3dGeWaitSendDL(void) {
    while (NNS_G3dGeBuffer.busy != 0) {}
}
#pragma thumb reset
