#include <nitro/types.h>

typedef struct {
    u16 cmd;
    u16 _2;
    u8 param[0x1c];
} UnkReq_020df124;

void *WMi_GetSystemWork(void);
s32 WMi_CheckInitialized(void);
void WMi_SetCallbackTable(u32 cmd, void *cb);
s32 WMi_SendCommandDirect(void *req, u32 size);
void MIi_CpuClear32(u32 data, void *dst, u32 size);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);

#pragma thumb on
s32 WM_SetMPParameter(void *cb, const void *param) {
    s32 r;
    UnkReq_020df124 req;

    WMi_GetSystemWork();
    r = WMi_CheckInitialized();
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(0x23, cb);
    MIi_CpuClear32(0, &req, 0x20);
    req.cmd = 0x23;
    MIi_CpuCopy32(param, req.param, 0x1c);
    r = WMi_SendCommandDirect(&req, 0x20);
    if (r == 0) {
        r = 2;
    }
    return r;
}
#pragma thumb reset
