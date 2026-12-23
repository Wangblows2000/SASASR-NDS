#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 b[6];
} UnkMac_0208a9c0;

typedef struct {
    u8 info[0x16];
    UnkMac_0208a9c0 mac;  /* 0x16 */
    u16 aid;              /* 0x1c */
} UnkEnt_0208a9c0;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
    UnkEnt_0208a9c0 ent[15];  /* 0x0e */
    u8 pad[0x1b140 - 0xe - 15 * 0x1e];
    u32 f1b140;
    u32 f1b144;
} UnkStruct_0212037c;

typedef struct {
    u16 f0;
    u8 pad2[8];
    UnkMac_0208a9c0 mac;  /* 0x0a */
} UnkArg_0208a9c0;

extern UnkStruct_0212037c *sWork_mov_mbp;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
s32 DWCi_MOV_MBP_GetState(void);
s32 DWCi_MOV_MBP_GetChildState(u16 aid);
void DWCi_MOV_MBP_CheckAllReboot(void);
void DWCi_MOV_MBP_KickChild(u16 aid);
void DWCi_MOV_MBP_AcceptChild(u16 aid);
void *MB_CommGetChildUser(u16 aid);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void DWCi_MOV_MBP_StartDownload(u16 aid);
void DWCi_MOV_MBP_ChangeState(s32 a);
void OS_Terminate(void);

void DWCi_MOV_MBP_ParentStateCallback(u16 aid, s32 ev, UnkArg_0208a9c0 *arg) {
    switch (ev) {
    case 1:
    case 4:
    case 5:
    case 6:
    case 8:
    case 11:
        break;
    case 2:
        if (DWCi_MOV_MBP_GetState() == 2) {
            UnkStruct_0212037c *p = sWork_mov_mbp;
            u32 e = OS_DisableInterrupts();
            p->f2 |= (u16)(1 << aid);
            OS_RestoreInterrupts(e);
            {
                u8 *d = sWork_mov_mbp->ent[aid - 1].mac.b;
                d[0] = arg->mac.b[0];
                d[1] = arg->mac.b[1];
                d[2] = arg->mac.b[2];
                d[3] = arg->mac.b[3];
                d[4] = arg->mac.b[4];
                d[5] = arg->mac.b[5];
            }
            sWork_mov_mbp->ent[aid - 1].aid = aid;
        }
        break;
    case 3:
        if (DWCi_MOV_MBP_GetChildState(aid) != 6) {
            u16 mask = ~(1 << aid);
            u32 e = OS_DisableInterrupts();
            sWork_mov_mbp->f2 &= mask;
            sWork_mov_mbp->f4 &= mask;
            sWork_mov_mbp->f6 &= mask;
            sWork_mov_mbp->f8 &= mask;
            sWork_mov_mbp->fa &= mask;
            sWork_mov_mbp->fc &= mask;
            OS_RestoreInterrupts(e);
            DWCi_MOV_MBP_CheckAllReboot();
        }
        break;
    case 10:
        if (DWCi_MOV_MBP_GetState() != 2) {
            DWCi_MOV_MBP_KickChild(aid);
        } else {
            void *src;
            sWork_mov_mbp->f4 |= (u16)(1 << aid);
            DWCi_MOV_MBP_AcceptChild(aid);
            src = MB_CommGetChildUser(aid);
            if (src) {
                MI_CpuCopy8(src, sWork_mov_mbp->ent[aid - 1].info, 0x16);
            }
        }
        break;
    case 14:
        sWork_mov_mbp->f4 &= (u16)~(1 << aid);
        sWork_mov_mbp->f6 |= (u16)(1 << aid);
        if (DWCi_MOV_MBP_GetState() == 3) {
            DWCi_MOV_MBP_StartDownload(aid);
        }
        break;
    case 7:
        sWork_mov_mbp->f8 &= (u16)~(1 << aid);
        sWork_mov_mbp->fa |= (u16)(1 << aid);
        break;
    case 9:
        sWork_mov_mbp->fa &= (u16)~(1 << aid);
        sWork_mov_mbp->fc |= (u16)(1 << aid);
        DWCi_MOV_MBP_CheckAllReboot();
        break;
    case 12:
        if (DWCi_MOV_MBP_GetState() == 4) {
            DWCi_MOV_MBP_ChangeState(5);
        } else {
            DWCi_MOV_MBP_ChangeState(0);
        }
        if (sWork_mov_mbp->f1b144) {
            sWork_mov_mbp->f1b144 = 0;
        }
        if (sWork_mov_mbp->f1b140) {
            sWork_mov_mbp->f1b140 = 0;
        }
        break;
    case 13:
        switch (arg->f0) {
        case 8:
            break;
        case 1:
        case 2:
        case 9:
            DWCi_MOV_MBP_ChangeState(7);
            break;
        }
        break;
    default:
        OS_Terminate();
        break;
    }
}

#pragma thumb reset
