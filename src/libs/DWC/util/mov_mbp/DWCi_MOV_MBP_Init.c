#include <nitro/types.h>
#include <w29/mb37c.h>

#pragma thumb on

typedef struct {
    u8 lo : 4;
    u8 hi : 4;
    u8 len;
    u16 name[10];
} UnkGame_w29;

void MI_CpuCopy8(const void *src, void *dst, u32 n);
s32 MB_Init(void *a, UnkGame_w29 *g, s32 b, s32 c, s32 d);
void OS_Terminate(void);
void MB_SetParentCommParam(s32 a, s32 b);
void MB_CommSetParentStateCallback(void (*cb)(void *));
void DWCi_MOV_MBP_ChangeState(s32 a);
void DWCi_MOV_MBP_ParentStateCallback(void *arg);

void DWCi_MOV_MBP_Init(s32 a, s32 b) {
    UnkGame_w29 g;
    u8 *owner = (u8 *)0x02fffc80;
    g.lo = 1;
    g.len = owner[0x1a];
    MI_CpuCopy8(owner + 6, g.name, 0x14);
    g.hi = 0;
    {
        UnkStruct_0212037c z = {0, 0, 0, 0, 0, 0, 0};
        *sWork_mov_mbp = z;
    }
    *(void **)((u8 *)sWork_mov_mbp + 0x1b140) = (u8 *)sWork_mov_mbp + 0x10040;
    if (MB_Init(*(void **)((u8 *)sWork_mov_mbp + 0x1b140), &g, a, b, 2) != 0) {
        OS_Terminate();
    }
    MB_SetParentCommParam(0x100, 1);
    MB_CommSetParentStateCallback(DWCi_MOV_MBP_ParentStateCallback);
    DWCi_MOV_MBP_ChangeState(1);
}

#pragma thumb reset
