#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x40];
    s32 state;
    s32 f44;
} UnkCtx_0208b7dc;

typedef struct {
    void (*cb)(u32, const char *, ...);
    UnkCtx_0208b7dc *ctx;
} UnkGlob_0208b7dc;

extern UnkGlob_0208b7dc sState_mov_wh;
extern char data_0210e92c[];
extern char data_0210e950[];
extern void DWCi_MOV_WH_ChangeSysState(s32 state);
extern void DWCi_MOV_WH_Reset(void);
extern BOOL DWCi_MOV_WH_StateInEndChildKeyShare(void);
extern BOOL DWCi_MOV_WH_StateInEndChildMP(void);
extern BOOL DWCi_MOV_WH_StateInEndParentKeyShare(void);
extern BOOL DWCi_MOV_WH_StateInEndParentMP(void);

void DWCi_MOV_WH_Finalize(void) {
    s32 st = sState_mov_wh.ctx->state;
    if (st == 1) {
        void (*cb)(u32, const char *, ...) = sState_mov_wh.cb;
        if (cb != 0) {
            cb(0x8000000, data_0210e92c);
        }
    } else {
        void (*cb)(u32, const char *, ...) = sState_mov_wh.cb;
        if (cb != 0) {
            /* "DWCi_MOV_WH_Finalize, state = %d\n" */
            cb(0x8000000, data_0210e950, st);
        }
        if (sState_mov_wh.ctx->state != 6 && sState_mov_wh.ctx->state != 5 && sState_mov_wh.ctx->state != 4) {
            DWCi_MOV_WH_ChangeSysState(3);
            DWCi_MOV_WH_Reset();
            return;
        }
        DWCi_MOV_WH_ChangeSysState(3);
        switch (sState_mov_wh.ctx->f44) {
        case 3:
            if (!DWCi_MOV_WH_StateInEndChildKeyShare()) {
                DWCi_MOV_WH_Reset();
            }
            break;
        case 1:
        case 5:
            if (!DWCi_MOV_WH_StateInEndChildMP()) {
                DWCi_MOV_WH_Reset();
            }
            break;
        case 2:
            if (!DWCi_MOV_WH_StateInEndParentKeyShare()) {
                DWCi_MOV_WH_Reset();
            }
            break;
        case 0:
        case 4:
            if (!DWCi_MOV_WH_StateInEndParentMP()) {
                DWCi_MOV_WH_Reset();
            }
            break;
        }
    }
}

#pragma thumb reset
