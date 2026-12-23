#include <nitro/types.h>
#include "libs/DWC/ac/ac_connect.h"
#include "libs/DWC/ac/ac_apkey.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/DWC/ac/ac_list.h"
#include "libs/DWC/ac/ac_main.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_tick.h"
#include "libs/NitroSDK/os/os_valarm.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

typedef struct UnkBits_0206e8ec UnkBits_0206e8ec;
typedef struct UnkBits_0206e9b8 UnkBits_0206e9b8;
typedef struct UnkBits_0206ec38 UnkBits_0206ec38;
typedef struct UnkEnt_0206e8ec UnkEnt_0206e8ec;
typedef struct UnkEnt_0206e9b8 UnkEnt_0206e9b8;
typedef struct W60Blk10Head W60Blk10Head;
typedef struct W60Flags_d0c W60Flags_d0c;

struct UnkBits_0206ec38 {
    u8 lo : 2;
    u8 hi : 6;
};

struct UnkEnt_0206e8ec {
    u8 pad0[0x15];
    u8 f15;
    u8 pad16[0x2c - 0x16];
    u16 f2c;
};

struct UnkBits_0206e8ec {
    u8 lo : 2;
    u8 mode : 2;
    u8 hi : 4;
};

struct W60Blk10Head {
    u8 pad0[0x300];
    SearchEntry slot[9];    /* 0x300 */
    u8 pad444[0x470 - 0x444];
    WMBssDesc ent[1];      /* 0x470 */
};

struct W60Flags_d0c {
    u8 mode : 4;
    u8 b4 : 1;
    u8 b5 : 1;
    u8 busy : 1;
    u8 b7 : 1;
};

struct UnkBits_0206e9b8 {
    u8 lo : 2;
    u8 mode : 2;
    u8 hi : 4;
};

struct UnkEnt_0206e9b8 { u8 b[0xc0]; };

#pragma thumb on

s32 DWCi_AC_ProcessConnect(void) {
    s32 r = DWCi_AC_GetState();
    DWCi_AC_GetMemory(0x10);
    switch (r) {
    case 7:
        r = ((s32 (*)(void))DWCi_AC_PrepareConnect)();
        break;
    case 8:
        r = ((s32 (*)(void))DWCi_AC_TryConnect)();
        break;
    }
    return r;
}

s32 DWCi_AC_PrepareConnect(u8 *c)
{
    UnkEnt_0206e8ec *e = (UnkEnt_0206e8ec *)((c + 0x470) + c[0xd13] * 0xc0);

    c[0xd0d] = DWCi_AC_SelectApType(c);
    MI_CpuFill8(c + 0xcb8, 0, 0x52);
    if (DWCi_AC_MakeWepKey(c, c[0xd0d], c + 0xcb8)) {
        ((UnkBits_0206e8ec *)(c + 0xd0b))->mode = 1;
        if (!((e->f2c >> 4) & 1)) {
            (c + 0x444)[c[0xd13] * 4] = 3;
            return 9;
        }
        if (c[0xd0d] == 6 && e->f15 == 0) {
            (c + 0x444)[c[0xd13] * 4] = 3;
            return 9;
        }
    } else {
        ((UnkBits_0206e8ec *)(c + 0xd0b))->mode = 0;
        if (((e->f2c >> 4) & 1) == 1) {
            (c + 0x444)[c[0xd13] * 4] = 3;
            return 9;
        }
    }
    c[0xd15] = 0;
    c[0xd14] = 0;
    return 8;
}

s32 DWCi_AC_TryConnect(u8 *c)
{
    s32 s = WCM_GetPhase();
    UnkEnt_0206e9b8 *e = (UnkEnt_0206e9b8 *)(c + 0x470) + c[0xd13];

    if (s == 3) {
        u32 m = DWCi_AC_GetPowerModeOption((s32)c);

        u8 cnt;

        c[0xd15]++;
        cnt = *(volatile u8 *)(c + 0xd15);
        if (cnt > 3) {
            c[0xd15] = 0;
            (c + 0x444)[c[0xd13] * 4] = 1;
            return 9;
        }
        if (cnt != 1) {
            if (c[0xd14] == 1) {
                ((UnkBits_0206e9b8 *)(c + 0xd0b))->mode = 0;
            } else if (c[0xd14] == 2) {
                c[0xd15] = 0;
                (c + 0x444)[c[0xd13] * 4] = 3;
                return 9;
            } else if (c[0xd14] == 3) {
                c[0xd15] = 0;
                (c + 0x444)[c[0xd13] * 4] = 4;
                return 9;
            } else if (cnt == 3) {
                ((UnkBits_0206e9b8 *)(c + 0xd0b))->mode = 0;
            }
        }
        ((s32 (*)(void *, void *, u32))WCM_ConnectAsync)(e, c + 0xcb8, DWCi_AC_GetAuthModeOption((s32)c) | m);
    } else if (s == 9) {
        c[0xd15] = 0;
        *(u64 *)(c + 0xcb0) = OS_GetTick();
        return 10;
    } else if (s == 11) {
        DWCi_AC_SetError(0);
        return 0x11;
    } else if (s > 11) {
        DWCi_AC_SetError(4);
        return 0x11;
    }
    return 8;
}
#pragma thumb reset

/* 0x24-byte slot at blk10 + 0x300 */

/* 0xc0-byte entry at blk10 + 0x470 */

/* Alternate view used by the send/retry functions. */

#pragma thumb on

u8 DWCi_AC_SelectApType(u8 *o) {
    WMBssDesc *e;
    s32 ret;
    s32 cnt;
    u8 n;
    s32 i;
    e = &((W60Blk10Head *)o)->ent[o[0xd13]];
    cnt = 0;
    ret = 0;
    n = DWCi_AC_CountSearchEntries();

    if (!((W60Flags_d0c *)(o + 0xd0c))->busy) {
        if (e->ssidLength == 0x20) {
            ret = DWCi_AC_GetNintendoApType(e);
            if (ret > 0) {
                cnt++;
            } else {
                ret = cnt;
            }
        } else if (e->ssidLength == 8) {
            ret = DWCi_AC_GetFreespotApType((u8 *)e);
            if (ret != 0) {
                cnt++;
            } else {
                ret = cnt;
            }
        }
        for (i = 0; i < n; i++) {
            if (e->ssidLength == ((W60Blk10Head *)o)->slot[i].ssidLength &&
                strncmp(e->ssid, ((W60Blk10Head *)o)->slot[i].ssid, e->ssidLength) == 0) {
                if (cnt == 0) {
                    ret = ((W60Blk10Head *)o)->slot[i].apType;
                } else {
                    ((W60Blk10Head *)o)->slot[i].isDuplicate = 1;
                    ((W60Flags_d0c *)(o + 0xd0c))->busy = 1;
                }
                cnt++;
            }
        }
    } else {
        i = cnt;
        for (; cnt < n; cnt++) {
            if (((W60Blk10Head *)o)->slot[cnt].isDuplicate == 1) {
                if (i == 0) {
                    ((W60Blk10Head *)o)->slot[cnt].isDuplicate = 0;
                    ret = ((W60Blk10Head *)o)->slot[cnt].apType;
                }
                i++;
            }
        }
        if (i == 1) {
            ((W60Flags_d0c *)(o + 0xd0c))->busy = 0;
        }
    }
    return ret;
}

s32 DWCi_AC_GetPowerModeOption(s32 p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xd0b) << 0x1e) >> 0x1e) == 1) {
        return 0x30000;
    }
    return 0x20000;
}

s32 DWCi_AC_GetAuthModeOption(s32 p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xd0b) << 0x1c) >> 0x1e) == 1) {
        return 0xc0000;
    }
    return 0x80000;
}

BOOL DWCi_AC_MakeWepKey(u8 *o, s32 kind, u8 *out) {
    switch (kind) {
    case 2:
        o += 0x100;
    case 1:
        o += 0x100;
    case 0:
        out[0] = ((UnkBits_0206ec38 *)(o + 0xe6))->lo;
        MI_CpuCopy8(o + 0x80, out + 2, 0x10);
        break;
    case 5:
        o += 0x100;
    case 4:
        o += 0x100;
    case 3:
        out[0] = 1;
        MI_CpuCopy8(o + 0xd1, out + 2, 5);
        break;
    case 6:
        out[0] = 2;
        ((void (*)(void *, void *))DWCi_AC_MakeUsbWepKey)(o + 0x47c + o[0xd13] * 0xc0, out + 2);
        break;
    case 7:
        out[0] = 2;
        DWCi_AC_MakeShopWepKey(o + 0x47c + o[0xd13] * 0xc0, out + 2);
        break;
    case 8:
    case 9:
        break;
    }
    if (out[0] != 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset

