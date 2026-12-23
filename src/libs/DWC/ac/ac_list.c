#include <nitro/types.h>
#include "libs/DWC/ac/ac_list.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct UnkBits_0206fd50 UnkBits_0206fd50;
typedef struct UnkBits_0206fdcc UnkBits_0206fdcc;
typedef struct W23Nibbles W23Nibbles;
typedef struct W23Slot W23Slot;

struct W23Nibbles {
    u8 lo : 4;
    u8 hi : 4;
};

struct UnkBits_0206fd50 {
    u8 val : 7;
    u8 flag : 1;
};

/* 0x24-byte entries at blk10 + 0x300 (9 entries). */
struct W23Slot {
    u8 unk0;
    u8 type;      /* 0x01 */
    u8 unk2;
    u8 len;       /* 0x03 */
    u8 data[0x20]; /* 0x04 */
};

struct UnkBits_0206fdcc {
    u8 val : 7;
    u8 flag : 1;
};

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

BOOL DWCi_AC_BuildSearchList(s32 mode) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    switch (mode) {
    case 0:
        MIi_CpuClear32(0, o + 0x300, 0x144);
        o[0xd10] = DWCi_AC_BuildBroadcastSsidList(o);
        break;
    case 1:
        o[0xd10] = ((u8 (*)(void))DWCi_AC_CountDirectedAps)();
        o[0xd0f] = DWCi_AC_FindDirectedAp(o);
        if (o[0xd10] == 0) {
            return FALSE;
        }
        break;
    case 2:
        MIi_CpuClear32(0, o + 0x300, 0x144);
        o[0xd0f] = 0;
        o[0xd10] = DWCi_AC_BuildHiddenSsidList(o);
        if (o[0xd10] == 0) {
            return FALSE;
        }
        break;
    }
    return TRUE;
}

#pragma thumb reset

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

/* 0x24-byte entries at blk10 + 0x300 (9 entries). */

#pragma thumb on

s32 DWCi_AC_GetFreespotApType(u8 *x) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    u8 k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 6) {
        s32 n = 8;
        if (strncmp(x + 0xc, kSsidFreespot, n) == 0) {
            return n;
        }
    }
    return 0;
}

#pragma thumb reset

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

u8 DWCi_AC_CountSearchEntries(void) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    u8 i;
    for (i = 0; i < 9; i++) {
        if (((W23Slot *)(o + 0x300))[i].len == 0) {
            break;
        }
    }
    return i;
}

#pragma thumb reset

/* 0x24-byte entries at blk10 + 0x300 (9 entries). */

#pragma thumb on

u8 DWCi_AC_BuildBroadcastSsidList(u8 *o) {
    u8 i;
    u8 k;
    SearchEntry *e = (SearchEntry *)(o + 0x300);
    i = DWCi_AC_AddUserSsids(o);
    e += i;
    k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 6) {
        s32 n = 8;
        MI_CpuCopy8(kSsidFreespot, e->ssid, n);
        e->ssidLength = n;
        e->apType = n;
        i++;
    }
    return i;
}

#pragma thumb reset

/* 0x24-byte entries at blk10 + 0x300 (9 entries). */

#pragma thumb on

u8 DWCi_AC_BuildHiddenSsidList(u8 *o) {
    u8 i;
    u8 k;
    SearchEntry *e = (SearchEntry *)(o + 0x300);
    i = DWCi_AC_AddUserSsids(o);
    e += i;
    k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 4) {
        s32 n = 8;
        MI_CpuCopy8(data_0210c028, e->ssid, n);
        e->ssidLength = n;
        e->apType = 6;
        i++;
        e++;
    }
    k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 7) {
        s32 n = 8;
        MI_CpuCopy8(kSsidWayport2, e->ssid, n);
        e->ssidLength = n;
        e->apType = 9;
        i++;
        e++;
    }
    k = ((W23Nibbles *)(o + 0xd0c))->lo;
    if (k == 0 || k == 8) {
        s32 n = 0xb;
        MI_CpuCopy8(kSsidNintendoWfc, e->ssid, n);
        e->ssidLength = n;
        e->apType = 0xa;
        i++;
    }
    return i;
}

#pragma thumb reset

/* 0x24-byte entries at blk10 + 0x300 (9 entries). */

#pragma thumb on

static inline BOOL copySlot(SearchEntry *e, const u8 *src, u8 type) {
    u8 j;
    for (j = 0; j < 0x20; j++) {
        if (src[j] == 0) {
            break;
        }
        e->ssid[j] = src[j];
    }
    if (j != 0) {
        e->ssidLength = j;
        e->apType = type;
        return TRUE;
    }
    return FALSE;
}

u8 DWCi_AC_AddUserSsids(u8 *o) {
    s32 k;
    u8 cnt;
    u8 *b;
    SearchEntry *e;
    e = (SearchEntry *)(o + 0x300);
    cnt = 0;
    b = o;
    for (k = 0; k < 3; k++) {
        u8 m = ((W23Nibbles *)(o + 0xd0c))->lo;
        if ((m == 0 || m == k + 1) && b[0xe7] != 0xff) {
            if (copySlot(e, b + 0x40, k)) {
                cnt++;
                e++;
            }
            if (b[0xe7] == 1) {
                if (copySlot(e, b + 0x60, k + 3)) {
                    cnt++;
                    e++;
                }
            }
        }
        b += 0x100;
    }
    return cnt;
}

u8 DWCi_AC_CountDirectedAps(u8 *o) {
    u8 cnt = 0;
    s32 i;
    for (i = 0; i < o[0xd12]; i++) {
        if (o[i * 4 + 0x444] == 0 &&
            *(u16 *)(o + i * 0xc0 + 0x4a6) - 1 != ((UnkBits_0206fd50 *)(o + 0x447))[i * 4].val) {
            ((UnkBits_0206fd50 *)(o + 0x447))[i * 4].flag = 0;
            cnt++;
        } else {
            ((UnkBits_0206fd50 *)(o + 0x447))[i * 4].flag = 1;
        }
    }
    return cnt;
}

u8 DWCi_AC_FindDirectedAp(u8 *o) {
    u8 i;
    u8 r = 0;
    for (i = 0; i < o[0xd12]; i++) {
        if (((UnkBits_0206fdcc *)(o + i * 4 + 0x447))->flag == 0) {
            r = i;
            break;
        }
    }
    return r;
}

#pragma thumb reset

