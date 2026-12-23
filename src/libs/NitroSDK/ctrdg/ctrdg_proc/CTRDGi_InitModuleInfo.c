#include <nitro/types.h>

typedef struct {
    u32 busy;
    u32 irq;
} UnkLock_020e01d8;

typedef struct {
    u32 speed;
    u32 phi;
} UnkSave_020e01d8;

typedef struct {
    vu16 ack;
    u16 lockId;
} UnkSync_020e01d8;

typedef struct {
    u16 makerCode;
    u8 gameCode[3];
    u8 _5;
    u16 f6;
    u32 f8;
} UnkBoot_020e01d8;

/* Fixed main RAM address, placed with the CodeWarrior absolute-address syntax:
 * a plain integer constant is rematerialised after the loop instead of kept. */
extern UnkBoot_020e01d8 hwBoot : 0x02fffc30;

extern u32 sWork_ctrdg_proc;
extern UnkSync_020e01d8 CTRDGi_Work;
extern u8 sHeaderBuf_ctrdg_proc[];
extern u8 data_0212c2c4[];

u32 OS_SetIrqMask(u32 mask);
void CTRDGi_LockByProcessor(u16 id, UnkLock_020e01d8 *l);
void CTRDGi_ChangeLatestAccessCycle(UnkSave_020e01d8 *p);
void CTRDGi_RestoreAccessCycle(UnkSave_020e01d8 *p);
void CTRDGi_UnlockByProcessor(u16 id, UnkLock_020e01d8 *l);
void DC_InvalidateRange(void *p, u32 size);
void MIi_DmaCopy16(u32 dma, const void *src, void *dst, u32 size, BOOL flag);
BOOL CTRDG_IsExisting(void);
void MIi_CpuCopy32(const void *src, void *dst, u32 size);
void DC_FlushAll(void);
void CTRDGi_SendtoPxi(u32 data);
void WaitByLoop(s32 n);

#pragma thumb on
#pragma opt_rotateloops off
#pragma opt_common_subs off
void CTRDGi_InitModuleInfo(void)
{
    UnkLock_020e01d8 lock;
    UnkSave_020e01d8 save;
    u32 oldMask;
    u32 buf;
    u16 oldIme;
    s32 wait;
    int i;
    UnkBoot_020e01d8 *boot;
    u32 hdr;

    if (sWork_ctrdg_proc != 0) {
        return;
    }
    sWork_ctrdg_proc = 1;
    if (!(*(vu16 *)0x04000300 & 1)) {
        return;
    }
    oldMask = OS_SetIrqMask(0x40000);
    oldIme = *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    CTRDGi_LockByProcessor(CTRDGi_Work.lockId, &lock);
    wait = (*(vu16 *)0x04000204 & 0x8000) >> 15;
    CTRDGi_ChangeLatestAccessCycle(&save);
    *(vu16 *)0x04000204 &= ~0x8000;
    buf = (u32)sHeaderBuf_ctrdg_proc;
    DC_InvalidateRange((void *)(buf + 0x80), 0x40);
    buf += 0x80;
    MIi_DmaCopy16(1, (void *)0x08000080, (void *)buf, 0x40, 1);
    *(vu16 *)0x04000204 = (u16)((*(vu16 *)0x04000204 & ~0x8000) | (wait << 15));
    CTRDGi_RestoreAccessCycle(&save);
    CTRDGi_UnlockByProcessor(CTRDGi_Work.lockId, &lock);
    if (*(u8 *)0x02ffff9b != 0 || *(u8 *)0x02ffff9a == 0) {
        hdr = (u32)sHeaderBuf_ctrdg_proc;
        boot = &hwBoot;
        boot->makerCode = *(u16 *)(hdr + 0xbe);
        for (i = 0; i < 3; i++) {
            *(u8 *)((u32)boot + i + 2) = *(u8 *)(hdr + i + 0xb5);
        }
        boot->f6 = *(u16 *)(hdr + 0xb0);
        boot->f8 = *(u32 *)(hdr + 0xac);
        *(u8 *)0x02ffff9b = CTRDG_IsExisting() ? 1 : 0;
        *(u8 *)0x02ffff9a = 1;
    }
    MIi_CpuCopy32((void *)0xffff0020, data_0212c2c4, 0x9c);
    DC_FlushAll();
    CTRDGi_SendtoPxi((((u32)sHeaderBuf_ctrdg_proc - 0x02000000) >> 5) << 6 | 1);
    while (CTRDGi_Work.ack != 1) {
        WaitByLoop(1);
    }
    {
        u16 prev = *(vu16 *)0x04000208;
        *(vu16 *)0x04000208 = oldIme;
        (void)prev;
    }
    OS_SetIrqMask(oldMask);
}
#pragma thumb reset
