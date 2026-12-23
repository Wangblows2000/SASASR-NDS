#include <nitro/types.h>
typedef struct {
    s32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
} UnkStruct_0211bb34;
extern UnkStruct_0211bb34 gUiDevice;
extern u32 sBoundTexture;
void NNS_G3dGeFlushBuffer(void);
#pragma thumb on
void UiDevice_Begin(void) {
    gUiDevice.f10 = 0;
    gUiDevice.fc = 0;
    sBoundTexture = 0;
    NNS_G3dGeFlushBuffer();
    *(vu32 *)0x04000440 = 2;
    *(vu32 *)0x04000454 = 0;
    {
        s32 z = gUiDevice.f0;
        *(vs32 *)0x04000470 = 0;
        *(vs32 *)0x04000470 = 0;
        *(vs32 *)0x04000470 = z;
    }
}
#pragma thumb reset
