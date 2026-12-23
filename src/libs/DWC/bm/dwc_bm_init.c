#include <nitro/types.h>
#include "libs/DWC/bm/dwc_bm_init.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/bm/dwc_util_wifiidtool.h"
#include "libs/MSL/common/mem.h"
#include "libs/NitroSDK/math/crc.h"
#include "libs/NitroSDK/mi/mi_memory.h"

#pragma thumb on

s32 DWC_BM_Init(DWCBackupWork *p) {
    BOOL ok[4];
    s32 i = 0;
    BOOL changed;
    u16 c;

    MI_CpuFill8(p, 0, sizeof(DWCBackupWork));
    if (!DWCi_BACKUPlInit((u8 *)p)) {
        return -10001;
    }
    MATHi_CRC16InitTableRev((u16 *)p->crcTable, 0xa001);
    if (!((BOOL (*)(DWCBackupWork *))DWCi_BACKUPlRead)(p)) {
        return -10001;
    }
    MI_CpuFill8(ok, i, sizeof(ok));
    for (i = 0; i < 3; i++) {
        c = MATH_CalcCRC16(p->crcTable, &p->pages[i], (void *)0xfe);
        if (c == p->pages[i].crc && checkAp((u8 *)&p->pages[i])) {
            ok[i] = TRUE;
        }
    }
    c = MATH_CalcCRC16(p->crcTable, &p->pages[3], (void *)0xfe);
    if (c == p->pages[3].crc) {
        ok[3] = TRUE;
    }
    if (ok[0] && ok[1] && ok[2] && ok[3]) {
        DWCi_BACKUPlSetWiFi((s32)p->pages[0].wifi);
        return 0;
    }
    if (!ok[0] && !ok[1] && !ok[2] && !ok[3]) {
        init_dwc_bm_init((u8 *)p);
        if (DWCi_BACKUPlWriteAll((u8 *)p)) {
            return 0;
        }
        return -10000;
    }
    if ((!ok[0] || !ok[1]) && (!ok[2] || !ok[3])) {
        init_dwc_bm_init((u8 *)p);
        if (DWCi_BACKUPlWriteAll((u8 *)p)) {
            return 0;
        }
        return -10000;
    }
    if (!ok[0] && !ok[1]) {
        init_dwc_bm_init((u8 *)p);
        if (DWCi_BACKUPlWriteAll((u8 *)p)) {
            return -10003;
        }
        return -10000;
    }
    if (!ok[0]) {
        initPage((s32)p, 0);
        MI_CpuCopy8(p->pages[1].wifi, p->pages[0].wifi, 0xe);
        p->pages[0].usedMask = p->pages[1].usedMask;
    } else if (!ok[1]) {
        initPage((s32)p, 1);
        MI_CpuCopy8(p->pages[0].wifi, p->pages[1].wifi, 0xe);
        p->pages[1].usedMask = p->pages[0].usedMask;
    }
    DWCi_BACKUPlSetWiFi((s32)p->pages[0].wifi);
    if (!ok[2]) {
        initPage((s32)p, 2);
    }
    if (!ok[3]) {
        MIi_CpuClear16(0, &p->pages[3], 0x100);
    }
    changed = FALSE;
    for (i = 0; i < 3; i++) {
        if (!ok[i] && (p->pages[0].usedMask & (1 << i))) {
            p->pages[0].usedMask &= (u8)~(1 << i);
            p->pages[1].usedMask = p->pages[0].usedMask;
            changed = TRUE;
        }
    }
    if (!DWCi_BACKUPlWriteAll((u8 *)p)) {
        return -10000;
    }
    return changed ? -10002 : 0;
}

BOOL checkAp(u8 *c) {
    u8 mask[4];
    if (c[0xe7] == 0xff) {
        return TRUE;
    }
    if (c[0xe7] > 2) {
        return FALSE;
    }
    if (!DWC_BACKUPlCheckSsid(c + 0x40)) {
        return FALSE;
    }
    if (memcmp(c + 0xc0, kZeroAddress_dwc_bm_init, 4) != 0) {
        if (!DWC_BACKUPlCheckAddress(c + 0xc4)) {
            return FALSE;
        }
        if (c[0xd0] > 0x20) {
            return FALSE;
        }
        DWCi_BACKUPlConvMaskAddr(c[0xd0], mask);
        if (!DWC_BACKUPlCheckIp(c + 0xc0, mask)) {
            return FALSE;
        }
    }
    if (memcmp(c + 0xc8, kZeroAddress_dwc_bm_init, 4) != 0) {
        if (!DWC_BACKUPlCheckAddress(c + 0xc8) && !DWC_BACKUPlCheckAddress(c + 0xcc)) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 init_dwc_bm_init(u8 *buf) {
    u8 info[0x14];
    s32 i;
    u8 *src;
    MIi_CpuClear16(0, buf, 0x400);
    for (i = 0; i < 3; i++) {
        buf[i * 0x100 + 0xe7] = 0xff;
    }
    DWCi_AUTH_GetNewWiFiInfo((DWCWiFiInfo *)info);
    src = DWCi_BACKUPlConvWifiInfo((const DWCWiFiInfo *)info);
    for (i = 0; i < 2; i++) {
        MI_CpuCopy8(src, buf + i * 0x100 + 0xf0, 0xe);
    }
    return 0;
}

void initPage(s32 p0, s32 p1) {
    MIi_CpuClear16(0, (void *)((s32)p0 + ((s32)p1 << 8)), 0x100);
    *(u8 *)(((s32)p0 + ((s32)p1 << 8)) + 0xe7) = 0xff;
}

#pragma thumb reset

