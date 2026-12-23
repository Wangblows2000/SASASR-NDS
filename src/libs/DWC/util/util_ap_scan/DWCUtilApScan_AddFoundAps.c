#include <nitro/types.h>
#include <w62/w62.h>

#pragma thumb on

typedef struct {
    u8 name[0x20];
    u8 mac[6];
    u16 f26;
    u8 f28;
    u8 pad29;
} UnkEntry_02088810;

typedef struct {
    u8 pad0[4];
    u8 mac[6];
    u8 pada[2];
    u8 fc[0x20];
    u16 f2c;
    u8 pad2e[0x3c - 0x2e];
    u16 f3c;
} UnkBss_02088810;

typedef struct {
    u8 pad0[0xe];
    u16 count;
    UnkBss_02088810 *bss[0x10];
    u16 f50[0x10];
} UnkScan_02088810;

typedef struct {
    u8 id;
    u8 len;
    u16 pad;
    u8 *data;
} UnkElem_02088810;

typedef struct {
    u8 n;
    u8 pad[3];
    UnkElem_02088810 el[0x10];
} UnkInfo_02088810;

extern u8 *sWork_util_ap_scan;
extern u8 kZeroBssid_util_ap_scan[];
extern u8 kWpaOui_util_ap_scan[];

void DC_InvalidateRange(void *p, u32 n);
s32 memcmp(const void *a, const void *b, u32 n);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void WM_GetOtherElements(UnkInfo_02088810 *info, UnkBss_02088810 *b);

void DWCUtilApScan_AddFoundAps(UnkScan_02088810 *scan) {
    UnkEntry_02088810 *list = (UnkEntry_02088810 *)(sWork_util_ap_scan + 0x1300);
    s32 i;
    UnkBss_02088810 *b;
    s32 j;
    UnkEntry_02088810 *e;
    s32 n;
    UnkInfo_02088810 info;

    DC_InvalidateRange(sWork_util_ap_scan + 0xf00, 0x400);
    for (i = 0; i < scan->count; i++) {
        b = scan->bss[i];
        if (b->fc[0] == 0 || b->f3c != 0) {
            continue;
        }
        for (j = 0; j < 0x14; j++) {
            if (memcmp(b->mac, list[j].mac, 6) == 0) {
                break;
            }
        }
        if (j == 0x14) {
            for (j = 0; j < 0x14; j++) {
                if (memcmp(list[j].mac, kZeroBssid_util_ap_scan, 6) == 0) {
                    break;
                }
            }
            if (j == 0x14) {
                return;
            }
        }
        e = &list[j];
        MI_CpuCopy8(b->mac, e->mac, 6);
        MI_CpuCopy8(b->fc, e->name, 0x20);
        e->f26 = scan->f50[i];
        if (!(b->f2c & 0x10)) {
            e->f28 = 0;
            continue;
        }
        e->f28 = 1;
        WM_GetOtherElements(&info, b);
        n = info.n;
        for (j = 0; j < n; j++) {
            if (info.el[j].id == 0x30) {
                e->f28 = 2;
                break;
            }
            if (info.el[j].id == 0xdd && info.el[j].len >= 4 &&
                memcmp(info.el[j].data, kWpaOui_util_ap_scan, 4) == 0) {
                e->f28 = 2;
                break;
            }
        }
    }
}

#pragma thumb reset
