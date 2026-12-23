#include <nitro/types.h>
#include <w188/tp.h>

void PXI_Init(void);
BOOL PXI_IsCallbackReady(u32 tag, u32 flag);
void PXI_SetFifoRecvCallback(u32 tag, void (*cb)(u32, u32, BOOL));
void TPi_TpCallback(u32 tag, u32 data, BOOL err);

#pragma thumb on
void TP_Init(void) {
    W188TpState *st = &sWork_tp;
    if (st->init) {
        return;
    }
    st->init = 1;
    PXI_Init();
    st->idx = 0;
    st->cb = NULL;
    st->buf = NULL;
    st->state = 0;
    st->calibOn = 0;
    st->busy = 0;
    st->err = 0;
    while (!PXI_IsCallbackReady(6, 1)) {
    }
    PXI_SetFifoRecvCallback(6, TPi_TpCallback);
}
#pragma thumb reset
