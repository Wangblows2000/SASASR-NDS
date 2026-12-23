#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0[0xc4];
    u8 fc4[0x20];
    u8 fe4[0x597 - 0xe4];
    u8 f597;
    u8 f598;
    u8 f599;
    u8 pad59a[0x5a4 - 0x59a];
    u8 blk[0x14];
    u8 *file;
    u8 *buf;
    u8 pad5c0[6];
    u16 f5c6;
    u8 pad5c8[2];
    u8 active;
    u8 pad5cb;
    u8 *f5cc;
    u8 *f5d0;
} UnkEnt_020d247c;

typedef struct {
    u8 pad0[0x1300];
    u8 f1300[0x1524 - 0x1300];
    u8 num;
    u8 pad1525[0x1788 - 0x1525];
    UnkEnt_020d247c ent[16];
    u8 pad[0x74e0 - 0x1788 - 16 * 0x5d4];
    u8 f74e0[0x800];
    u8 f7ce0[4];
} UnkWork_020d247c;

extern UnkWork_020d247c *gMBParentWork;
extern u8 sFileCount_mb_common;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
BOOL MBi_IsStarted(void);
void MBi_MakeDownloadFileInfo(void *ent, void *buf);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
BOOL MBi_get_blockinfotable(void *info, void *hdr);
void MB_MakeGameInfo(void *a, void *file, void *b);
void MB_AddGameInfo(void *a);
BOOL MBi_IsTaskAvailable(void);
void MBi_InitTaskInfo(void *a);
void MBi_InitTaskThread(void *a, u32 n);

BOOL MB_RegisterFile(u8 *file, u8 *buf) {
    u8 idx = 0xff;
    u32 irq;
    u8 i;
    UnkWork_020d247c *w;
    UnkEnt_020d247c *ents;

    irq = OS_DisableInterrupts();
    if (!MBi_IsStarted()) {
        OS_RestoreInterrupts(irq);
        return FALSE;
    }
    w = gMBParentWork;
    if (w->num + 1 > 16) {
        OS_RestoreInterrupts(irq);
        return FALSE;
    }
    for (i = 0; i < 16; i++) {
        if (w->ent[i].file == file) {
            OS_RestoreInterrupts(irq);
            return FALSE;
        }
        if (w->ent[i].active == 0) {
            idx = i;
            break;
        }
    }
    if (i == 16) {
        OS_RestoreInterrupts(irq);
        return FALSE;
    }
    w->ent[idx].file = file;
    ents = gMBParentWork->ent;
    MBi_MakeDownloadFileInfo(&ents[idx], buf);
    MI_CpuCopy8(file + 0x1c, ents[idx].fc4, 0x20);
    if (!MBi_get_blockinfotable(gMBParentWork->ent[idx].blk, &ents[idx])) {
        OS_RestoreInterrupts(irq);
        return FALSE;
    }
    MB_MakeGameInfo(gMBParentWork->ent[idx].fe4, file, gMBParentWork->f1300);
    gMBParentWork->ent[idx].f599 = idx;
    MB_AddGameInfo(gMBParentWork->ent[idx].fe4);
    gMBParentWork->ent[idx].f597 = sFileCount_mb_common++;
    gMBParentWork->ent[idx].f5c6 = 1;
    gMBParentWork->ent[idx].buf = buf;
    gMBParentWork->ent[idx].f5cc = buf + 0x1e8;
    gMBParentWork->ent[idx].f5d0 = buf + 0x258;
    if (*(u32 *)(gMBParentWork->ent[idx].f5cc + 0x6c) != 0 && !MBi_IsTaskAvailable()) {
        MBi_InitTaskInfo(gMBParentWork->f7ce0);
        MBi_InitTaskThread(gMBParentWork->f74e0, 0x800);
    }
    gMBParentWork->ent[idx].active = 1;
    gMBParentWork->num++;
    OS_RestoreInterrupts(irq);
    return TRUE;
}

#pragma thumb reset
