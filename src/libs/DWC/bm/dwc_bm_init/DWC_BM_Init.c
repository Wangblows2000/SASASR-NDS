#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0xef];
    u8 flags;
    u8 info[0xe];
    u16 crc;
} UnkBlk_02074578;

typedef struct {
    UnkBlk_02074578 blk[4];
    u8 pad400[0x100];
    u8 table[0x200];
} UnkSave_02074578;

void MI_CpuFill8(void *dst, s32 v, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void MIi_CpuClear16(u32 val, void *dst, u32 len);
void MATHi_CRC16InitTableRev(void *table, u32 poly);
u16 MATH_CalcCRC16(void *table, const void *data, u32 n);
BOOL DWCi_BACKUPlInit(UnkSave_02074578 *p);
BOOL DWCi_BACKUPlRead(UnkSave_02074578 *p);
BOOL checkAp(UnkBlk_02074578 *b);
void DWCi_BACKUPlSetWiFi(u8 *info);
void init_dwc_bm_init(UnkSave_02074578 *p);
BOOL DWCi_BACKUPlWriteAll(UnkSave_02074578 *p);
void initPage(UnkSave_02074578 *p, s32 n);

s32 DWC_BM_Init(UnkSave_02074578 *p) {
    BOOL ok[4];
    s32 i = 0;
    BOOL changed;
    u16 c;

    MI_CpuFill8(p, 0, sizeof(UnkSave_02074578));
    if (!DWCi_BACKUPlInit(p)) {
        return -10001;
    }
    MATHi_CRC16InitTableRev(p->table, 0xa001);
    if (!DWCi_BACKUPlRead(p)) {
        return -10001;
    }
    MI_CpuFill8(ok, i, sizeof(ok));
    for (i = 0; i < 3; i++) {
        c = MATH_CalcCRC16(p->table, &p->blk[i], 0xfe);
        if (c == p->blk[i].crc && checkAp(&p->blk[i])) {
            ok[i] = TRUE;
        }
    }
    c = MATH_CalcCRC16(p->table, &p->blk[3], 0xfe);
    if (c == p->blk[3].crc) {
        ok[3] = TRUE;
    }
    if (ok[0] && ok[1] && ok[2] && ok[3]) {
        DWCi_BACKUPlSetWiFi(p->blk[0].info);
        return 0;
    }
    if (!ok[0] && !ok[1] && !ok[2] && !ok[3]) {
        init_dwc_bm_init(p);
        if (DWCi_BACKUPlWriteAll(p)) {
            return 0;
        }
        return -10000;
    }
    if ((!ok[0] || !ok[1]) && (!ok[2] || !ok[3])) {
        init_dwc_bm_init(p);
        if (DWCi_BACKUPlWriteAll(p)) {
            return 0;
        }
        return -10000;
    }
    if (!ok[0] && !ok[1]) {
        init_dwc_bm_init(p);
        if (DWCi_BACKUPlWriteAll(p)) {
            return -10003;
        }
        return -10000;
    }
    if (!ok[0]) {
        initPage(p, 0);
        MI_CpuCopy8(p->blk[1].info, p->blk[0].info, 0xe);
        p->blk[0].flags = p->blk[1].flags;
    } else if (!ok[1]) {
        initPage(p, 1);
        MI_CpuCopy8(p->blk[0].info, p->blk[1].info, 0xe);
        p->blk[1].flags = p->blk[0].flags;
    }
    DWCi_BACKUPlSetWiFi(p->blk[0].info);
    if (!ok[2]) {
        initPage(p, 2);
    }
    if (!ok[3]) {
        MIi_CpuClear16(0, &p->blk[3], 0x100);
    }
    changed = FALSE;
    for (i = 0; i < 3; i++) {
        if (!ok[i] && (p->blk[0].flags & (1 << i))) {
            p->blk[0].flags &= (u8)~(1 << i);
            p->blk[1].flags = p->blk[0].flags;
            changed = TRUE;
        }
    }
    if (!DWCi_BACKUPlWriteAll(p)) {
        return -10000;
    }
    return changed ? -10002 : 0;
}

#pragma thumb reset
