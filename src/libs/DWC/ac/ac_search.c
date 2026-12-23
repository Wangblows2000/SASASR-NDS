#include <nitro/types.h>
#include "libs/DWC/ac/ac_search.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/DWC/ac/ac_list.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/DWC/match/dwc_match.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

typedef struct UnkBits_020700d4 UnkBits_020700d4;
typedef struct UnkBits_020703b8 UnkBits_020703b8;
typedef struct UnkBits_020706a4 UnkBits_020706a4;
typedef struct UnkBits_020707f4 UnkBits_020707f4;
typedef struct W60Blk10_02070258 W60Blk10_02070258;
typedef struct W60Ent_02070258 W60Ent_02070258;

struct UnkBits_020706a4 {
    u8 lo : 4;
    u8 hi : 4;
};

struct UnkBits_020700d4 {
    u8 lo : 4;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 b6 : 1;
    u8 b7 : 1;
};

struct UnkBits_020703b8 {
    u8 lo : 4;
    u8 hi : 4;
};

struct UnkBits_020707f4 {
    u8 lo : 4;
    u8 hi : 4;
};

struct W60Ent_02070258 {
    u8 pad0[4];
    u8 f4[8];      /* 0x04 */
    u8 fc[0x2a];   /* 0x0c */
    u16 f36;       /* 0x36 */
    u8 pad38[0xc0 - 0x38];
};

struct W60Blk10_02070258 {
    u8 pad0[0x300];
    SearchEntry slot[9];        /* 0x300 */
    FoundAp flags[11];      /* 0x444 */
    W60Ent_02070258 ent[11];       /* 0x470 */
    u64 tick;                        /* 0xcb0 */
    u8 padcb8[0xd0f - 0xcb8];
    u8 idx;                          /* 0xd0f */
    u8 padd10;
    s8 sel;                          /* 0xd11 */
};

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

u32 DWCi_AC_ProcessDisconnect(void) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    u32 r = 9;
    switch (WCM_GetPhase()) {
    case 3:
        r = o[0xd0e];
        if (((UnkBits_020700d4 *)(o + 0xd0c))->b6 == 1) {
            (o + o[0xd13] * 4)[0x444] = 0;
            r = 7;
        } else if (r >= 3 && r <= 5) {
            DWCi_AC_StartSearch(r);
        }
        break;
    case 6:
        WCM_EndSearchAsync();
        break;
    case 9:
        WCM_DisconnectAsync();
        break;
    case 12:
        WCM_TerminateAsync();
        DWCi_AC_SetError(4);
        r = 0x11;
        break;
    case 11:
        DWCi_AC_SetError(0);
        r = 0x11;
        break;
    }
    return r;
}

#pragma thumb reset

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

u32 DWCi_AC_ProcessSearch(void) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    u32 st = DWCi_AC_GetState();
    s32 m = WCM_GetPhase();
    if (st == 2 && m == 3) {
        u32 v = WCM_GetAllowedChannel();
        s32 i;
        for (i = 0; i <= 12; i++) {
            if ((0x1000 >> i) & v) {
                break;
            }
        }
        *(u16 *)(o + 0xd1e) = 13 - i;
        *(u16 *)(o + 0xd22) = 300;
        *(u16 *)(o + 0xd24) = 150;
        st = DWCi_AC_StartFirstSearch(o);
    } else if (st == 6) {
        st = DWCi_AC_SelectAp((W60Blk10_02070718 *)o, st);
    } else if (m == 3 || m == 6) {
        st = DWCi_AC_SelectAp((W60Blk10_02070718 *)o, st);
        if (st == 7) {
        } else if (st == 3) {
            st = DWCi_AC_ProcessBroadcastSearch(o);
        } else if (st == 4) {
            st = DWCi_AC_ProcessDirectedSearch((W60Blk10 *)o);
        } else if (st == 5) {
            st = DWCi_AC_ProcessHiddenSearch((DWCiAcSearch *)o);
        }
    } else if (m == 11) {
        DWCi_AC_SetError(0);
        return 0x11;
    } else if (m > 11) {
        DWCi_AC_SetError(4);
        return 0x11;
    }
    return st;
}

void DWCi_AC_AddHiddenChannel(s32 p0) {
    s32 t0 = DWCi_AC_GetMemory(0x10);
    s32 t1 = *(u16 *)((u8 *)t0 + 0xd1e);
    s32 v2 = (s32)p0;
    if ((u32)(s32)p0 > (u32)t1) {
        v2 = t1;
    }
    *(u16 *)((u8 *)t0 + 0xd16) = (*(u16 *)((u8 *)t0 + 0xd16) | (1 << (v2 - 0x1)));
}

void DWCi_AC_StartSearch(s32 mode) {
    W60Blk10_02070258 *o = (W60Blk10_02070258 *)DWCi_AC_GetMemory(0x10);

    switch (mode) {
    case 3:
        o->tick = OS_GetTick();
        WCM_SearchAsync((s32)WCM_Bssid_Any, (s32)WCM_Essid_Any, (0x10 << 17) | kChannelOptions_ac_search[o->sel]);
        break;
    case 4: {
        BOOL ok = TRUE;
        u16 bit = 1 << (o->ent[o->idx].f36 - 1);
        if (!(WCM_GetAllowedChannel() & bit)) {
            ok = FALSE;
        }
        if (ok == TRUE) {
            o->tick = OS_GetTick();
            WCM_SearchAsync((s32)o->ent[o->idx].f4, (s32)o->ent[o->idx].fc, (u16)(0x300000 | (o->ent[o->idx].f36 - 1)));
        } else {
            o->flags[o->idx].isDirectedDone = 1;
        }
        break;
    }
    case 5:
        o->tick = OS_GetTick();
        WCM_SearchAsync((s32)WCM_Bssid_Any, (s32)o->slot[o->idx].ssid, 0x300000 | kChannelOptions_ac_search[o->sel]);
        break;
    }
}

u32 DWCi_AC_StartFirstSearch(u8 *o) {
    *(u64 *)(o + 0xcb0) = OS_GetTick();
    o[0xd11] = DWCi_AC_GetFirstChannel(0);
    *(u64 *)(o + 0xcb0) = OS_GetTick();
    WCM_SearchAsync((s32)WCM_Bssid_Any, (s32)WCM_Essid_Any, kChannelOptions_ac_search[(s8)o[0xd11]] | 0x200000);
    return 3;
}

u32 DWCi_AC_RestartSearch(u8 *o) {
    o[0xd15] = 0;
    ((UnkBits_020703b8 *)(o + 0xd0b))->hi++;
    DWCi_AC_BuildSearchList(0);
    o[0xd11] = DWCi_AC_GetFirstChannel(1);
    return 3;
}

u32 DWCi_AC_ProcessBroadcastSearch(u8 *o) {
    u64 ms = _ll_udiv((OS_GetTick() - *(u64 *)(o + 0xcb0)) << 6, 0x82ea);
    if (ms >= *(u16 *)(o + 0xd22)) {
        o[0xd11] = DWCi_AC_GetNextChannel((s8)o[0xd11]);
        if ((s8)o[0xd11] == -1) {
            return DWCi_AC_GoToNextSearch(o, 3);
        }
        *(u64 *)(o + 0xcb0) = OS_GetTick();
        WCM_SearchAsync((s32)WCM_Bssid_Any, (s32)WCM_Essid_Any, kChannelOptions_ac_search[(s8)o[0xd11]] | 0x200000);
    }
    return 3;
}

#pragma thumb reset

/* 0x24-byte slot at blk10 + 0x300 */

/* 0xc0-byte entry at blk10 + 0x470 */

#pragma thumb on

s32 DWCi_AC_ProcessDirectedSearch(W60Blk10 *o) {
    u64 ms = _ll_udiv((OS_GetTick() - o->tick) << 6, 0x82ea);

    if (ms >= o->timeout || o->flags[o->idx].isDirectedDone == 1) {
        o->flags[o->idx].isDirectedDone = 1;
        for (; o->idx < o->n; o->idx++) {
            if (!o->flags[o->idx].isDirectedDone) {
                break;
            }
        }
        if (o->n <= o->idx) {
            o->idx = 0;
            return DWCi_AC_GoToNextSearch((u8 *)o, 4);
        } else {
            BOOL ok = TRUE;
            u16 bit = 1 << (o->ent[o->idx].f36 - 1);
            if (!(WCM_GetAllowedChannel() & bit)) {
                ok = FALSE;
            }
            if (ok == TRUE) {
                o->tick = OS_GetTick();
                WCM_SearchAsync((s32)o->ent[o->idx].f4, (s32)o->ent[o->idx].fc, (u16)(0x300000 | (o->ent[o->idx].f36 - 1)));
            } else {
                o->flags[o->idx].isDirectedDone = 1;
            }
        }
    }
    return 4;
}

#pragma thumb reset

/* 0x24-byte slot at blk10 + 0x300 */

/* 0xc0-byte entry at blk10 + 0x470 */

/* Alternate view used by the send/retry functions. */

#pragma thumb on

s32 DWCi_AC_ProcessHiddenSearch(DWCiAcSearch *o) {
    u64 ms = _ll_udiv((OS_GetTick() - o->startTick) << 6, 0x82ea);

    if (ms >= o->directedTimeout || o->entries[o->entryIndex].isFound == 1) {
        o->entries[o->entryIndex].isFound = 0;
        o->entryIndex++;
        if (o->entryCount <= o->entryIndex) {
            o->retryCount++;
            o->entryIndex = 0;
            o->channelIndex = DWCi_AC_GetHiddenChannel();
        }
        if (o->channelIndex < 0) {
            o->retryCount = 0;
            return DWCi_AC_GoToNextSearch((u8 *)o, 5);
        }
        o->startTick = OS_GetTick();
        WCM_SearchAsync((s32)WCM_Bssid_Any, (s32)o->entries[o->entryIndex].ssid, 0x300000 | kChannelOptions_ac_search[o->channelIndex]);
    }
    return 5;
}

u32 DWCi_AC_GoToNextSearch(u8 *o, u32 st) {
    switch (st) {
    case 3:
        if (o[0xd12] != 0 || *(u16 *)(o + 0xd16) != 0) {
            if (DWCi_AC_BuildSearchList(1) == 1) {
                st = 4;
                break;
            }
            st = DWCi_AC_StartHiddenSearch(o);
            break;
        }
        if (((UnkBits_020706a4 *)(o + 0xd0b))->hi < 1) {
            st = DWCi_AC_RestartSearch(o);
        } else {
            st = 6;
        }
        break;
    case 4:
        st = DWCi_AC_StartHiddenSearch(o);
        break;
    case 5:
        if (((UnkBits_020706a4 *)(o + 0xd0b))->hi < 1) {
            st = DWCi_AC_RestartSearch(o);
        } else {
            st = 6;
        }
        break;
    }
    DWCi_AC_StartSearch(st);
    return st;
}

s32 DWCi_AC_SelectAp(W60Blk10_02070718 *o, s32 st) {
    u8 i;
    u8 n;

    if (st == 0x11) {
        return st;
    }
    n = o->n;
    for (i = 0; i < n; i++) {
        if (o->rec[i].result == 0) {
            break;
        }
    }
    if (st == 6) {
        if (n == i) {
            if (i == 0) {
                DWCi_AC_SetError(5);
            } else {
                DWCi_AC_SetError(6);
            }
            return 0x11;
        }
    } else {
        if (n == 0) {
            return st;
        }
        if (n == i) {
            return st;
        }
        if (o->bits.b5 == 1 && o->rec[i].level < 0x14) {
            return st;
        }
        if (o->rec[i].apType >= 7 && o->rec[i].apType <= 10) {
            return st;
        }
        if (o->bits.b7 == 1 && ((BOOL (*)(void *))DWCi_AC_unk_0206e368)(o->ent[i]) == 0) {
            return st;
        }
    }
    o->cur = i;
    if (WCM_EndSearchAsync() != 1) {
        o->fd0e = st;
        st = 7;
    }
    return st;
}

u32 DWCi_AC_StartHiddenSearch(u8 *o) {
    if (*(u16 *)(o + 0xd16) != 0 && DWCi_AC_BuildSearchList(2) == 1) {
        o[0xd11] = DWCi_AC_GetHiddenChannel();
        if ((s8)o[0xd11] < 0) {
            o[0xd15] = 0;
            return DWCi_AC_GoToNextSearch(o, 5);
        }
        return 5;
    }
    if (((UnkBits_020707f4 *)(o + 0xd0b))->hi < 1) {
        return DWCi_AC_RestartSearch(o);
    }
    return 6;
}

#pragma thumb reset

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

static inline BOOL bitSet(u16 bit) {
    if (WCM_GetAllowedChannel() & bit) {
        return TRUE;
    } else {
        return FALSE;
    }
}

s8 DWCi_AC_GetFirstChannel(BOOL odd) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    s32 i;
    u16 bit;
    if (!odd) {
        i = 0;
        bit = 1;
    } else {
        i = 1;
        bit = 2;
    }
    for (; i <= *(u16 *)(o + 0xd1e); i += 2) {
        if (bitSet(bit) == TRUE) {
            break;
        }
        bit <<= 2;
    }
    if (i > *(u16 *)(o + 0xd1e)) {
        return odd ? 1 : 0;
    }
    return i;
}

#pragma thumb reset

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

s8 DWCi_AC_GetNextChannel(s8 i) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    u16 bit;
    i += 2;
    bit = 1 << i;
    for (; i <= *(u16 *)(o + 0xd1e); i += 2) {
        if (bitSet(bit) == TRUE) {
            break;
        }
        bit <<= 2;
    }
    if (i > *(u16 *)(o + 0xd1e)) {
        i = -1;
    }
    return i;
}

#pragma thumb reset

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

s8 DWCi_AC_GetHiddenChannel(void) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    u32 mask = *(u16 *)(o + 0xd16);
    u8 i;
    u8 cnt;
    if (mask == 0) {
        return -1;
    }
    i = 0;
    cnt = 0;
    for (; i < *(u16 *)(o + 0xd1e); i++) {
        s32 bit = 1 << i;
        if (mask & bit) {
            if (cnt == o[0xd15]) {
                if (bitSet(bit) == TRUE) {
                    return i;
                }
                o[0xd15]++;
            }
            cnt++;
        }
    }
    return -1;
}

#pragma thumb reset

