#include <nitro/types.h>
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/MSL/common/mem.h"
#include "libs/NitroSDK/math/crc.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_spinLock.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroSDK/pxi/pxi_fifo.h"
#include "libs/Runtime/nitro/ll_mul.h"

typedef struct UnkStruct_0211dd00_DWCi_BACKUPlConvWifiInfo UnkStruct_0211dd00_DWCi_BACKUPlConvWifiInfo;
typedef struct UnkStruct_0211dd00_NVRAMm_ExecuteCommand UnkStruct_0211dd00_NVRAMm_ExecuteCommand;

struct UnkStruct_0211dd00_DWCi_BACKUPlConvWifiInfo {
    u8 pad0[0x11];
    u8 b11;
    u8 pad12[4];
    u8 b16;
    u8 b17;
};

struct UnkStruct_0211dd00_NVRAMm_ExecuteCommand {
    vu16 f0;
    u8 pad2[2];
    vu32 f4;
};

#pragma thumb on

void DWCi_BM_GetApInfo(s32 p0) {
    DWCi_BACKUPlReadPages(p0, 0, 3);
}

void DWCi_BM_GetWiFiInfo(UnkStruct_02073dec *p) {
    MI_CpuCopy8(sWiFi_dwc_backup, &p->f0[0], 6);
    p->f0[0] &= 0x7ffffffffffULL;
    {
        u64 *q;
        MI_CpuCopy8(data_0211dd11, &p->f0[1], 6);
        q = &p->f0[1];
        *q = (*q >> 3) & 0x7ffffffffffULL;
    }
    MI_CpuCopy8(data_0211dd16, &p->f10, 2);
    p->f10 >>= 6;
    p->f10 &= 0x3ff;
    MI_CpuCopy8(data_0211dd18, &p->f12, 2);
}

void DWCi_BACKUPlReadPages(s32 p0, s32 p1, s32 p2) {
    ((s32 (*)())readNvram)((*(u32 *)((u8 *)sNvram_dwc_backup + 0x8) + ((s32)p1 << 8)), ((s32)p2 << 8), p0, *(u32 *)((u8 *)sNvram_dwc_backup + 0x8));
}

void DWCi_BACKUPlWriteAndVerifyPage(s32 p0, s32 p1, s32 p2) {
    writeNvram((*(u32 *)((u8 *)sNvram_dwc_backup + 0x8) + ((s32)p1 << 8)), 0x100, (void *)p0);
    verify_dwc_backup(p0, p1, p2);
}

BOOL DWCi_BM_SetWiFiInfo(u32 a, u8 *buf) {
    s32 i;
    DWCi_BACKUPlConvWifiInfo((const DWCWiFiInfo *)a);
    MATHi_CRC16InitTableRev((u16 *)(buf + 0x200), 0xa001);
    for (i = 0; i < 2; i++) {
        if (!((BOOL (*)(u8 *, s32, u32))DWCi_BACKUPlReadPages)(buf, i, 1)) {
            OS_Terminate();
            return FALSE;
        }
        MI_CpuCopy8(sWiFi_dwc_backup, buf + 0xf0, 0xe);
        *(u16 *)(buf + 0xfe) = MATH_CalcCRC16(buf + 0x200, buf, (void *)0xfe);
        while (!((BOOL (*)(u8 *, s32, u8 *))DWCi_BACKUPlWriteAndVerifyPage)(buf, i, buf + 0x100)) {
        }
    }
    if (writeDisable()) {
        return TRUE;
    }
    return FALSE;
}

s32 DWCi_BACKUPlInit(u8 *p0) {
    s32 t0 = readNvram(0x20, 0x20, p0);
    if (t0 == 0) {
        return 0;
    }
    *(u32 *)((u8 *)sNvram_dwc_backup + 0x8) = ((*(u16 *)p0 << 3) - 0x400);
    return 1;
}

void DWCi_BACKUPlRead(s32 p0) {
    DWCi_BACKUPlReadPages(p0, 0, 4);
}

BOOL DWCi_BACKUPlWritePage(u8 *buf, u32 *flags, u32 x) {
    s32 i;
    for (i = 0; i < 4; i++) {
        if (flags[i] != 0) {
            while (!((BOOL (*)(u8 *, s32, u32))DWCi_BACKUPlWriteAndVerifyPage)(buf + i * 0x100, i, x)) {
            }
        }
    }
    if (writeDisable()) {
        return TRUE;
    }
    return FALSE;
}

BOOL DWCi_BACKUPlWriteAll(u8 *buf) {
    s32 i;
    for (i = 0; i < 4; i++) {
        *(u16 *)(buf + 0xfe + i * 0x100) = MATH_CalcCRC16(buf + 0x500, buf + i * 0x100, (void *)0xfe);
        while (!((BOOL (*)(u8 *, s32, u8 *))DWCi_BACKUPlWriteAndVerifyPage)(buf + i * 0x100, i, buf + 0x400)) {
        }
    }
    if (writeDisable()) {
        return TRUE;
    }
    return FALSE;
}

void DWCi_BACKUPlSetWiFi(s32 p0) {
    MI_CpuCopy8((const void *)p0, sWiFi_dwc_backup, 0xe);
}

u8 DWCi_BACKUPlConvMaskCidr(const u8 *p) {
    s32 n;
    s32 i;
    s32 j;
    i = 0;
    n = 0;
    for (; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            if ((p[i] >> j) & 1) {
                n++;
            }
        }
    }
    return n;
}

void DWCi_BACKUPlConvMaskAddr(s32 bits, u8 *out) {
    s32 i;
    u32 mask = (0xffffffff >> bits) ^ 0xffffffff;
    for (i = 0; i < 4; i++) {
        out[i] = mask >> (24 - i * 8);
    }
}

BOOL DWC_BACKUPlCheckSsid(const u8 *s) {
    s32 i;
    for (i = 0; i < 32; i++) {
        if (s[i] != 0) {
            return TRUE;
        }
    }
    return FALSE;
}

BOOL DWC_BACKUPlCheckIp(const void *a, const void *b) {
    u32 va;
    u32 vb;
    if (!((BOOL (*)(const void *, const void *))DWC_BACKUPlCheckAddress)(a, b)) {
        return FALSE;
    }
    MI_CpuCopy8(a, &va, 4);
    MI_CpuCopy8(b, &vb, 4);
    if (va & ~vb) {
        return TRUE;
    }
    return FALSE;
}

s32 DWC_BACKUPlCheckAddress(u8 *p0) {
    s32 t0 = *(u8 *)p0;
    if (t0 == 0x7f) {
        return 0;
    }
    if ((u32)t0 < (u32)1) {
        return 0;
    }
    if ((u32)t0 <= (u32)0xdf) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

static inline BOOL Read_020740cc(u32 addr, u32 size, u32 buf)
{
    if (PXI_SendWordByFifo(4, 0x02002300 | ((addr >> 16) & 0xff), 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(4, 0x10000 | (addr & 0xffff), 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(4, 0x20000 | (size >> 16), 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(4, 0x30000 | (size & 0xffff), 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(4, 0x40000 | (buf >> 16), 0) < 0) {
        return FALSE;
    }
    {
        s32 e = PXI_SendWordByFifo(4, 0x01050000 | (buf & 0xffff), 0);
        BOOL r = FALSE;
        if (e >= 0) {
            r = TRUE;
        }
        return r;
    }
}

static inline BOOL Write_020740cc(u32 addr, u32 size, u32 buf)
{
    if (PXI_SendWordByFifo(4, 0x02002500 | ((addr >> 16) & 0xff), 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(4, 0x10000 | (addr & 0xffff), 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(4, 0x20000 | size, 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(4, 0x30000 | (buf >> 16), 0) < 0) {
        return FALSE;
    }
    {
        s32 e = PXI_SendWordByFifo(4, 0x01040000 | (buf & 0xffff), 0);
        BOOL r = FALSE;
        if (e >= 0) {
            r = TRUE;
        }
        return r;
    }
}

static inline BOOL Status_020740cc(u32 p)
{
    if (PXI_SendWordByFifo(4, 0x02002200 | (p >> 24), 0) < 0) {
        return FALSE;
    }
    if (PXI_SendWordByFifo(4, 0x10000 | ((p >> 8) & 0xffff), 0) < 0) {
        return FALSE;
    }
    {
        s32 e = PXI_SendWordByFifo(4, 0x01020000 | ((p << 8) & 0xff00), 0);
        BOOL r = FALSE;
        if (e >= 0) {
            r = TRUE;
        }
        return r;
    }
}

static inline BOOL Cmd_020740cc(u32 w)
{
    {
        s32 e = PXI_SendWordByFifo(4, w, 0);
        BOOL r = FALSE;
        if (e >= 0) {
            r = TRUE;
        }
        return r;
    }
}

#pragma opt_loop_invariants off
#pragma thumb on

BOOL NVRAMm_ExecuteCommand(s32 state, u32 addr, u32 size, u32 buf)
{
    BOOL ok = FALSE;
    u64 start;
    u8 st;

    for (;;) {
        if (!ok) {
            (*(UnkStruct_0211dd00_NVRAMm_ExecuteCommand *)sNvram_dwc_backup).f4 = 0;
            switch (state) {
            case 0:
                break;
            case 1:
                ok = Read_020740cc(addr, size, buf);
                break;
            case 2:
                ok = Cmd_020740cc(0x03002000);
                break;
            case 3:
                ok = Write_020740cc(addr, size, buf);
                start = OS_GetTick();
                break;
            case 4:
            case 5:
                ok = Status_020740cc((u32)&sNvramStatus_dwc_backup);
                break;
            case 6:
                ok = Cmd_020740cc(0x03002d00);
                break;
            case 7:
                ok = Cmd_020740cc(0x03002100);
                break;
            }
        } else if ((*(UnkStruct_0211dd00_NVRAMm_ExecuteCommand *)sNvram_dwc_backup).f4 == 1) {
            ok = FALSE;
            if ((*(UnkStruct_0211dd00_NVRAMm_ExecuteCommand *)sNvram_dwc_backup).f0 != 0) {
                break;
            }
            switch (state) {
            case 0:
                break;
            case 1:
                return TRUE;
            case 2:
                state = 4;
                break;
            case 3:
                state = 5;
                break;
            case 4:
            case 5:
                DC_InvalidateRange(&sNvramStatus_dwc_backup, 1);
                if (state == 4) {
                    if (sNvramStatus_dwc_backup & 2) {
                        state = 3;
                        break;
                    }
                    return FALSE;
                }
                st = sNvramStatus_dwc_backup;
                if (!(st & 1)) {
                    return TRUE;
                }
                if ((st & 0x20) || _ll_udiv(((u64 (*)(u64, u64))_ull_mul)(OS_GetTick() - start, 64), 0x82ea) > 4000) {
                    state = 6;
                } else {
                    WaitByLoop(0x4000);
                }
                break;
            case 6:
                return FALSE;
            case 7:
                return TRUE;
            }
        }
    }
    return ok;
}

#pragma thumb reset
#pragma opt_loop_invariants reset

#pragma thumb on

BOOL readNvram(u32 addr, u32 size, void *buf) {
    DC_InvalidateRange(buf, size);
    while (!PXI_IsCallbackReady(4, 1)) {
    }
    ((void (*)(u32, void (*)(void)))PXI_SetFifoRecvCallback)(4, ((void (*)(void))Callback_NVRAM));
    for (;;) {
        if (((s32 (*)(u32, u32, u16, void *))NVRAMm_ExecuteCommand)(1, addr, size, buf) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }
    DC_InvalidateRange(buf, size);
    return TRUE;
}

void writeNvram(u32 addr, u32 size, void *buf) {
    while (!PXI_IsCallbackReady(4, 1)) {
    }
    ((void (*)(u32, void (*)(void)))PXI_SetFifoRecvCallback)(4, ((void (*)(void))Callback_NVRAM));
    DC_StoreRange(buf, size);
    for (;;) {
        if (NVRAMm_ExecuteCommand(2, addr, size, (u32)buf) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }
}

s32 verify_dwc_backup(s32 p0, s32 p1, s32 p2) {
    s32 t0 = ((s32 (*)())DWCi_BACKUPlReadPages)(p2, p1, 1);
    if (t0 == 0) {
        return 0;
    }
    s32 t1 = memcmp((const void *)p0, (const void *)p2, 0x100);
    s32 v2 = 1;
    if (t1 != 0) {
        v2 = 0;
    }
    return v2;
}

BOOL writeDisable(void) {
    while (!PXI_IsCallbackReady(4, 1)) {
    }
    ((void (*)(u32, void (*)(void)))PXI_SetFifoRecvCallback)(4, ((void (*)(void))Callback_NVRAM));
    for (;;) {
        if (NVRAMm_ExecuteCommand(7, 0, 0, 0) == 1) {
            break;
        }
        WaitByLoop(0x40000);
    }
    return TRUE;
}

s32 Callback_NVRAM(s32 p0, s32 p1, s32 p2) {
    *(u16 *)sNvram_dwc_backup = ((u32)((s32)p1 << 0x18) >> 0x18);
    *(u32 *)((u8 *)sNvram_dwc_backup + 0x4) = 1;
    if ((s32)p2 != 0) {
        *(u16 *)sNvram_dwc_backup = 0xff;
    }
    return *(u16 *)sNvram_dwc_backup;
}

u8 *DWCi_BACKUPlConvWifiInfo(const DWCWiFiInfo *p) {
    u64 t = (u64)p->tempUserId;
    u8 *ret = sWiFi_dwc_backup;
    MI_CpuCopy8(p, ret, 5);
    (*(UnkStruct_0211dd00_DWCi_BACKUPlConvWifiInfo *)sNvram_dwc_backup).b11 = ((p->userId >> 40) & 7) | ((t & 0x1f) << 3);
    t >>= 5;
    MI_CpuCopy8(&t, data_0211dd12, 4);
    (*(UnkStruct_0211dd00_DWCi_BACKUPlConvWifiInfo *)sNvram_dwc_backup).b16 = ((t >> 32) & 0x3f) | ((p->password & 3) << 6);
    (*(UnkStruct_0211dd00_DWCi_BACKUPlConvWifiInfo *)sNvram_dwc_backup).b17 = p->password >> 2;
    MI_CpuCopy8(&p->randomHistory, data_0211dd18, 2);
    return ret;
}

s32 DWCi_BACKUPlGetWifi(void) {
    return (s32)sWiFi_dwc_backup;
}

#pragma thumb reset

