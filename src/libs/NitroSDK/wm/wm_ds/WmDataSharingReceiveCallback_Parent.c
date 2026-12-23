#include <nitro/types.h>

typedef struct {
    u16 bitmap;
    u8 _2[0x1fe];
} UnkBuf_020df8c8;

typedef struct {
    UnkBuf_020df8c8 buf[4];
    u8 _800[8];
    u16 cur;          /* 0x808 */
    u8 _80a[0x818 - 0x80a];
    u16 mode;         /* 0x818 */
    u8 _81a[2];
    u16 state;        /* 0x81c */
} UnkCtx_020df8c8;

typedef struct {
    u16 _0;
    u16 err;          /* 0x02 */
    u16 cmd;          /* 0x04 */
    u8 _6[6];
    u32 data;         /* 0x0c */
    u16 _10;
    u16 aid;          /* 0x12 */
    u8 _14[8];
    UnkCtx_020df8c8 *ctx;  /* 0x1c */
} UnkArg_020df8c8;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void WmDataSharingReceiveData(UnkCtx_020df8c8 *c, u32 aid, u32 data);
void WmDataSharingSendDataSet(UnkCtx_020df8c8 *c, u32 x);

#pragma thumb on
void WmDataSharingReceiveCallback_Parent(UnkArg_020df8c8 *a) {
    UnkCtx_020df8c8 *c = a->ctx;

    if (c == NULL) {
        return;
    }
    if (a->err == 0) {
    switch (a->cmd) {
    case 0x15:
        WmDataSharingReceiveData(c, a->aid, a->data);
        WmDataSharingSendDataSet(c, 0);
        break;
    case 7:
        WmDataSharingSendDataSet(c, 0);
        break;
    case 9:
    case 0x1a: {
        s32 bit = 1 << a->aid;
        u32 e = OS_DisableInterrupts();
        u16 cur = c->cur;
        c->buf[cur].bitmap &= (u16)~bit;
        if (c->mode == 1) {
            c->buf[(u16)((cur + 1) & 3)].bitmap &= (u16)~bit;
        }
        OS_RestoreInterrupts(e);
        WmDataSharingSendDataSet(c, 0);
        if (c->mode == 1) {
            WmDataSharingSendDataSet(c, 0);
        }
        break;
    }
    case 0x19:
        break;
    }
    } else {
        c->state = 5;
    }
}
#pragma thumb reset
