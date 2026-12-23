#include <nitro/types.h>
#include "libs/DWC/ac/ac_callback.h"
#include "libs/DWC/ac/ac_apkey.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/DWC/ac/ac_search.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroWiFi/WCM/wcm_aplist.h"

typedef struct UnkEnt_0206e1dc UnkEnt_0206e1dc;
typedef struct UnkSub_0206e1dc UnkSub_0206e1dc;

struct UnkSub_0206e1dc {
    u8 pad0[0xb];
    u8 mode : 4;
    u8 rest : 4;
};

struct UnkEnt_0206e1dc {
    u8 mode : 4;
    u8 rest : 4;
};

#pragma thumb on

void DWCi_AC_OnFoundAp(WMBssDesc *o) {
    s32 r = -1;
    u8 *c = (u8 *)DWCi_AC_GetMemory(0x10);
    u8 a;
    ((UnkSub_0206e1dc *)DWCi_AC_GetMemory(1))->mode = 1;
    switch (DWCi_AC_GetState()) {
    case 3:
        a = c[0xd11];
        if (o->ssidLength == 0 || o->ssid[0] == 0) {
            DWCi_AC_AddHiddenChannel(o->channel);
        } else if (o->ssidLength == 1 && o->ssid[0] == 0x20) {
            DWCi_AC_AddHiddenChannel(o->channel);
            r = DWCi_AC_MatchSsidList(o, c[0xd10], (SearchEntry *)(c + 0x300));
        } else {
            r = DWCi_AC_MatchSsidList(o, c[0xd10], (SearchEntry *)(c + 0x300));
        }
        break;
    case 4:
        a = (u8)(*(u16 *)(c + c[0xd0f] * 0xc0 + 0x4a6) - 1);
        r = DWCi_AC_MatchFoundAp(o, (UnkCtx_0206e3c4 *)c);
        if (r >= 0) {
            (c + 0x447)[c[0xd0f] * 4] |= 0x80;
        }
        break;
    case 5:
        a = c[0xd11];
        r = DWCi_AC_MatchSsidList(o, 1, (SearchEntry *)((c + 0x300) + c[0xd0f] * 0x24));
        if (r >= 0) {
            ((UnkEnt_0206e1dc *)(c + 0x300))[c[0xd0f] * 0x24].mode = 1;
        }
        break;
    default:
        return;
    }
    if (r >= 0) {
        DWCi_AC_SortFoundAps(DWCi_AC_RegisterFoundAp(r, (UnkBss_0206e43c *)o, a, (UnkCtx_0206e43c *)c), (UnkCtx_0206e614 *)c);
    }
}

static inline u8 Bit4_0206e2f4(WMBssDesc *b) {
    return (b->capaInfo >> 4) & 1;
}
s32 DWCi_AC_GetNintendoApType(WMBssDesc *b) {
    DWCiAcSearch *c = (DWCiAcSearch *)DWCi_AC_GetMemory(0x10);
    if ((c->apSelect == 0 || c->apSelect == 4) && Bit4_0206e2f4(b) == 1 && DWCi_AC_IsUsbSsid((s32)b->ssid) == 1) {
        return 6;
    }
    if ((c->apSelect == 0 || c->apSelect == 5) && Bit4_0206e2f4(b) == 1 && DWCi_AC_IsShopSsid(b->ssid) == 1) {
        return 7;
    }
    return -1;
}

s32 DWCi_AC_unk_0206e368(void) {
    return 0;
}

#pragma opt_dead_assignments off
static inline u32 Len_0206e36c(SearchEntry *t) { return t->ssidLength; }
s32 DWCi_AC_MatchSsidList(WMBssDesc *b, s32 n, SearchEntry *tab) {
    s32 r;
    s32 i;
    volatile u32 l8;
    volatile u32 len;
    const u8 *ss;
    if (b->ssidLength == 0x20) {
        r = DWCi_AC_GetNintendoApType(b);
        if (r > 0) {
            return r;
        }
    }
    i = 0;
    if (i < n) {
        len = b->ssidLength;
        ss = b->ssid;
        l8 = (u8)len;
        do {
            if (l8 == Len_0206e36c(tab) && strncmp(ss, tab->ssid, len) == 0) {
                return tab->apType;
            }
            i++;
            tab++;
        } while (i < n);
    }
    return -1;
}
#pragma thumb reset
#pragma opt_dead_assignments reset

#pragma thumb on
s32 DWCi_AC_MatchFoundAp(WMBssDesc *b, UnkCtx_0206e3c4 *c) {
    s32 i;
    s32 r;
    s32 n;
    u16 len;
    if (b->ssidLength == 0x20) {
        r = DWCi_AC_GetNintendoApType(b);
        if (r > 0) {
            return r;
        }
    }
    n = c->count;
    i = 0;
    if (i < n) {
    len = b->ssidLength;
    do {
        if (len == c->bss[i].ssidLength && strncmp(b->ssid, c->bss[i].ssid, len) == 0) {
            return c->slot[i].id;
        }
        i++;
    } while (i < n);
    }
    return -1;
}

/* byte offset into bss[]; keep the MAC base and the entry offset separate */
#define ENT_MAC(c, off) ((u8 *)(c)->bss[0].mac + (off))
#define ENT_SSID(c, off) ((c)->bss[0].ssid + (off))

/* Locals of an inlined function get ascending stack slots in declaration order. */
static inline s32 FindBss_0206e43c(UnkBss_0206e43c *b, UnkCtx_0206e43c *c) {
    s32 n;
    s32 off;
    u8 m0;
    s32 r;
    s32 i;

    r = -1;
    i = 0;
    n = c->count;
    if (i < n) {
        m0 = b->mac[0];
        do {
            BOOL e1;
            BOOL e2;
            BOOL e3;
            BOOL e4;
            BOOL e5;

            e5 = FALSE;
            e4 = FALSE;
            e3 = FALSE;
            e2 = FALSE;
            e1 = FALSE;
            off = i * sizeof(UnkBss_0206e43c);
            if (m0 == ENT_MAC(c, off)[0] && b->mac[1] == ENT_MAC(c, off)[1]) {
                e1 = TRUE;
            }
            if (e1 && b->mac[2] == ENT_MAC(c, off)[2]) {
                e2 = TRUE;
            }
            if (e2 && b->mac[3] == ENT_MAC(c, off)[3]) {
                e3 = TRUE;
            }
            if (e3 && b->mac[4] == ENT_MAC(c, off)[4]) {
                e4 = TRUE;
            }
            if (e4 && b->mac[5] == ENT_MAC(c, off)[5]) {
                e5 = TRUE;
            }
            if (e5 && strncmp(b->ssid, ENT_SSID(c, off), b->len) == 0) {
                r = i;
                break;
            }
        } while (++i < n);
    }
    return r;
}

s32 DWCi_AC_RegisterFoundAp(int id, UnkBss_0206e43c *b, u8 v, UnkCtx_0206e43c *c) {
    s32 r = FindBss_0206e43c(b, c);

    if (r == -1) {
        DWCi_AC_AddFoundAp(id, (WMBssDesc *)b, v, (DWCiAcSearch *)c);
        if (c->count < 10) {
            c->count++;
        }
        r = 10;
    } else {
        DWCi_AC_UpdateFoundAp(r, (WMBssDesc *)b, v, (DWCiAcSearch *)c);
    }
    return r;
}

static inline u8 Conv_0206e554(u16 v) {
    if (v & 2) {
        return v >> 2;
    } else {
        return (v >> 2) + 25;
    }
}
void DWCi_AC_AddFoundAp(u8 id, WMBssDesc *b, u8 v, DWCiAcSearch *c) {
    FoundAp *s = &c->aps[10];
    WMBssDesc *d = &c->bss[10];
    u16 lv;
    s->apType = id;
    lv = b->rssi;
    if (c->requireGoodLevel == 1) {
        lv = Conv_0206e554(lv);
    }
    s->level = lv;
    s->heardChannel = v;
    WCMi_CopyBssDesc(b, d);
}

static inline u8 Conv_0206e5ac(u16 v) {
    if (v & 2) {
        return v >> 2;
    } else {
        return (v >> 2) + 25;
    }
}
void DWCi_AC_UpdateFoundAp(s32 idx, WMBssDesc *b, u8 v, DWCiAcSearch *c) {
    FoundAp *s = &c->aps[idx];
    WMBssDesc *d = &c->bss[idx];
    u16 lv = b->rssi;
    if (c->requireGoodLevel == 1) {
        lv = Conv_0206e5ac(lv);
    }
    if ((u8)lv > s->level) {
        s->level = lv;
        s->heardChannel = v;
    }
    MIi_CpuCopy32(b, d, 0xc0);
}

void DWCi_AC_SortFoundAps(int idx, UnkCtx_0206e614 *c) {
    UnkBss_0206e614 tb;
    FoundAp ts;
    FoundAp *slot = c->slot;
    UnkBss_0206e614 *bss = c->bss;
    int j;
    for (j = idx - 1; j >= 0; j--) {
        BOOL swap = FALSE;
        if (c->flag == 1 && ((s32 (*)(UnkBss_0206e614 *))DWCi_AC_unk_0206e368)(&bss[idx]) == 1) {
            if (slot[idx].level < slot[j].level) {
                if (((s32 (*)(UnkBss_0206e614 *))DWCi_AC_unk_0206e368)(&bss[j]) == 0)
                    swap = TRUE;
            } else {
                swap = TRUE;
            }
        } else if (slot[idx].apType >= 7 && slot[idx].apType <= 10) {
            if (slot[idx].level >= slot[j].level) {
                if ((slot[j].apType >= 7 && slot[j].apType <= 10) || slot[j].result + slot[j].apType + slot[j].level + slot[j].heardChannel + slot[j].isDirectedDone == 0)
                    swap = TRUE;
            }
        } else {
            if (slot[idx].level >= slot[j].level) {
                if (c->flag == 1) {
                    if (((s32 (*)(UnkBss_0206e614 *))DWCi_AC_unk_0206e368)(&bss[j]) == 0)
                        swap = TRUE;
                } else {
                    swap = TRUE;
                }
            } else if (slot[j].apType >= 7 && slot[j].apType <= 10) {
                swap = TRUE;
            }
        }
        if (swap == TRUE) {
            MIi_CpuCopy32(&slot[j], &ts, 4);
            MIi_CpuCopy32(&slot[idx], &slot[j], 4);
            MIi_CpuCopy32(&ts, &slot[idx], 4);
            MIi_CpuCopy32(&bss[j], &tb, 0xc0);
            MIi_CpuCopy32(&bss[idx], &bss[j], 0xc0);
            MIi_CpuCopy32(&tb, &bss[idx], 0xc0);
            idx = j;
        }
    }
    MIi_CpuClear32(0, &slot[10], 4);
    MIi_CpuClear32(0, &bss[10], 0xc0);
}

void DWCi_AC_WcmCallback(UnkStruct_0206e780 *ev) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    if (ev->type == 5) {
        if (ev->flag != 0) {
            switch (ev->code) {
            case 0xd:
                o[0xd14] = 1;
                return;
            case 0xf:
                o[0xd14] = 2;
                return;
            case 0x11:
                o[0xd14] = 3;
                return;
            default:
                o[0xd14] = 4;
                return;
            }
        }
    } else if (ev->type == 7) {
        DWCi_AC_OnFoundAp((WMBssDesc *)ev->arg);
    }
}

#pragma thumb reset

