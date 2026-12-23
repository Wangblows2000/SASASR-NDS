#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 src;
    u32 dst;
    u32 pad8[2];
    u32 len;
    u32 cb;
    u32 arg;
} UnkReq_02128e40;

extern u8 data_02128dc0[];
extern UnkReq_02128e40 data_02128e40;
void CARDi_BeginBackupCommand(u32 mode, u32 cb, u32 arg);
BOOL CARDi_ExecuteTask(void (*task)(void *), BOOL async);
void CARDi_RequestStreamCommandCore(void *c);

BOOL CARDi_RequestStreamCommand(u32 page, u32 src, u32 dst, u32 cb, u32 arg, BOOL async, u32 len, u32 x, u32 y) {
    CARDi_BeginBackupCommand(y == 0 ? 1 : 2, cb, arg);
    *(u32 *)(data_02128dc0 + 0x7c) = page;
    data_02128e40.src = src;
    data_02128e40.dst = dst;
    data_02128e40.len = len;
    data_02128e40.cb = x;
    data_02128e40.arg = y;
    return CARDi_ExecuteTask(CARDi_RequestStreamCommandCore, async);
}

#pragma thumb reset
