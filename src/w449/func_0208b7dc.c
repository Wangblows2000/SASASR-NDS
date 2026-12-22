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

extern UnkGlob_0208b7dc data_02120380;
extern char data_0210e92c[];
extern char data_0210e950[];
extern void func_0208ad44(s32 state);
extern void func_0208b7c8(void);
extern BOOL func_0208b1c0(void);
extern BOOL func_0208b1f8(void);
extern BOOL func_0208b10c(void);
extern BOOL func_0208b130(void);

void func_0208b7dc(void) {
    s32 st = data_02120380.ctx->state;
    if (st == 1) {
        void (*cb)(u32, const char *, ...) = data_02120380.cb;
        if (cb != 0) {
            cb(0x8000000, data_0210e92c);
        }
    } else {
        void (*cb)(u32, const char *, ...) = data_02120380.cb;
        if (cb != 0) {
            /* "DWCi_MOV_WH_Finalize, state = %d\n" */
            cb(0x8000000, data_0210e950, st);
        }
        if (data_02120380.ctx->state != 6 && data_02120380.ctx->state != 5 && data_02120380.ctx->state != 4) {
            func_0208ad44(3);
            func_0208b7c8();
            return;
        }
        func_0208ad44(3);
        switch (data_02120380.ctx->f44) {
        case 3:
            if (!func_0208b1c0()) {
                func_0208b7c8();
            }
            break;
        case 1:
        case 5:
            if (!func_0208b1f8()) {
                func_0208b7c8();
            }
            break;
        case 2:
            if (!func_0208b10c()) {
                func_0208b7c8();
            }
            break;
        case 0:
        case 4:
            if (!func_0208b130()) {
                func_0208b7c8();
            }
            break;
        }
    }
}

#pragma thumb reset
