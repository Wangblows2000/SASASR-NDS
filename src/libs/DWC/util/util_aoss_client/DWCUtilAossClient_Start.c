#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 type;      /* 0x00 */
    u8 pad1;
    u16 len;      /* 0x02 */
    u8 data[0x100]; /* 0x04 */
} UnkBlock_0207ec08;

typedef struct {
    u16 h0;                  /* 0x000 */
    UnkBlock_0207ec08 blk;   /* 0x002 */
    s16 v[5];                /* 0x106 */
    u8 f110[0x15c];          /* 0x110 */
} UnkObj_0207ec08;

typedef struct {
    u8 f0;
    u8 pad[3];
    UnkObj_0207ec08 *obj;
} UnkStruct_02120284;

extern UnkStruct_02120284 sWork_util_aoss_client;
extern u8 data_020fd8d4[];
void *DWCUtilHeap_Alloc(u32 size, u32 align);
void MIi_CpuClear16(u16 v, void *dst, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void OS_GetMacAddress(void *p);
BOOL AOSS_Init(void (*a)(void), void (*b)(void));
void OS_Terminate(void);
void DWCUtilAossClient_Alloc(void);
void DWCUtilAossClient_Free(void);

void DWCUtilAossClient_Start(void) {
    UnkBlock_0207ec08 blk;
    sWork_util_aoss_client.obj = DWCUtilHeap_Alloc(0x26c, 4);
    sWork_util_aoss_client.f0 = 0;
    MIi_CpuClear16(0, &blk, sizeof(blk));
    blk.type = 0x50;
    blk.len = 0xc;
    MI_CpuCopy8(data_020fd8d4, blk.data, 0xc);
    sWork_util_aoss_client.obj->h0 = 3;
    sWork_util_aoss_client.obj->blk = blk;
    sWork_util_aoss_client.obj->v[0] = 1;
    sWork_util_aoss_client.obj->v[1] = -1;
    sWork_util_aoss_client.obj->v[2] = 1;
    sWork_util_aoss_client.obj->v[3] = -1;
    sWork_util_aoss_client.obj->v[4] = -1;
    OS_GetMacAddress(sWork_util_aoss_client.obj->f110);
    if (AOSS_Init(DWCUtilAossClient_Alloc, DWCUtilAossClient_Free)) {
        OS_Terminate();
    }
}

#pragma thumb reset
