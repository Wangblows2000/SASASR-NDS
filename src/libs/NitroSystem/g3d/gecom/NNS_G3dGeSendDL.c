#include <nitro/types.h>
#include <w44/gebuf.h>

#pragma thumb on

extern u32 GXi_DmaId;

void simpleUnlock_(void *arg);
void MI_SendGXCommandAsyncFast(u32 ch, const void *src, u32 size, void (*cb)(void *), void *arg);
void MI_SendGXCommandAsync(u32 ch, const void *src, u32 size, void (*cb)(void *), void *arg);

static inline u32 GetCh(void) {
    return GXi_DmaId > 3 ? (u32)-1 : GXi_DmaId;
}

void NNS_G3dGeSendDL(const u32 *src, u32 size) {
    if (size < 0x100 || GXi_DmaId == (u32)-1) {
        NNS_G3dGeBufferOP_N(*src, src + 1, (size >> 2) - 1);
        return;
    }
    NNS_G3dGeFlushBuffer();
    NNS_G3dGeBuffer.dmaBusy = 1;
    if (NNS_G3dGeBuffer.useAsync) {
        MI_SendGXCommandAsyncFast(GetCh(), src, size, simpleUnlock_, (void *)&NNS_G3dGeBuffer.dmaBusy);
    } else {
        MI_SendGXCommandAsync(GetCh(), src, size, simpleUnlock_, (void *)&NNS_G3dGeBuffer.dmaBusy);
    }
}

#pragma thumb reset
