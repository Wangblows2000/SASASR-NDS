#include <nitro/types.h>
#include <w23/conn_0211bf70.h>

#pragma thumb on

typedef struct {
    void *cb1;  /* 0x00 */
    void *cb2;  /* 0x04 */
    u8 a;       /* 0x08 */
    u8 b;       /* 0x09 */
    u8 pad[2];
    u32 c;      /* 0x0c */
    u8 d;       /* 0x10 */
} UnkStruct_0206f434;

void MI_CpuFill8(void *dst, u8 val, u32 n);
s32 DWC_AC_Create(UnkStruct_0206f434 *req);
void DWCi_SetError(s32 a, s32 b);
void DWC_Alloc(void);
void DWC_Free(void);

void DWC_ConnectInetAsync(void) {
    UnkStruct_0206f434 req;
    W23Conn *w = sInet_dwc_connectinet.conn;
    if (w != NULL) {
        if (w->phase == 1) {
        MI_CpuFill8(&req, 0, sizeof(req));
        w = sInet_dwc_connectinet.conn;
        req.a = w->param8;
        req.b = w->parama;
        req.c = w->paramc;
        req.cb1 = DWC_Alloc;
        req.cb2 = DWC_Free;
        req.d = w->param10;
        w->phase = 2;
        if (DWC_AC_Create(&req) == 0) {
            DWCi_SetError(9, -0xc417);
        }
        }
    } else {
        DWCi_SetError(9, -0xc417);
    }
}

#pragma thumb reset
