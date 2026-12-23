#include <nitro/types.h>
#include "libs/DWC/ac/ac_error.h"
#include "libs/DWC/ac/ac_cleanup.h"
#include "libs/DWC/ac/ac_main.h"

typedef struct UnkBits_0206fa00 UnkBits_0206fa00;

struct UnkBits_0206fa00 {
    u8 lo : 4;
    u8 hi : 4;
};

#pragma thumb on

s32 DWCi_AC_ProcessError(void) {
    s32 t0 = DWCi_AC_GetMemory(1);
    s32 t1 = DWCi_AC_CleanupStep((u8 *)(t0 + 0xa));
    if (t1 == 1) {
        return 0x12;
    }
    return 0x11;
}

#pragma thumb reset

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

s32 DWCi_AC_GetErrorCode(void) {
    void *p = (void *)DWCi_AC_GetMemory(1);
    s32 k = DWCi_AC_GetError();
    if (k < 4) {
        return ((s32 (*)(void))DWCi_AC_GetFatalErrorCode)();
    }
    if (k < 5) {
        return DWCi_AC_GetWcmErrorCode();
    }
    if (k == 5) {
        return DWCi_AC_GetNoApErrorCode(p);
    }
    if (k == 7) {
        return -0xc5a7;
    }
    if (k == 8) {
        return -0xc60b;
    }
    return DWCi_AC_GetConnectErrorCode(p);
}

s32 DWCi_AC_GetFatalErrorCode(s32 k) {
    switch (k) {
    case 1:
        return -9;
    case 0:
        return -10;
    case 2:
        return -8;
    case 3:
        return -7;
    }
    return 0;
}

s32 DWCi_AC_GetWcmErrorCode(void) {
    return -6;
}

s32 DWCi_AC_GetNoApErrorCode(u8 *p0) {
    if (((u32)(*(u8 *)((u8 *)p0 + 0xb) << 0x1c) >> 0x1c) == 0) {
        return -50099;
    }
    return -51099;
}

s32 DWCi_AC_GetConnectErrorCode(WMGameInfo *p) {
    u32 v = p->userGameInfo[18];
    u8 m;
    s32 r;
    if (v == 0) {
        v = p->userGameInfo[5];
    }
    m = v;
    r = p->userGameInfo[6];
    if ((u32)r < 10) {
        if (p->userGameInfo[4] == 3) {
            r = -0xc79c - m;
        } else if (p->userGameInfo[4] == 4) {
            r = -0xc800 - m;
        } else {
            r = -0xc864 - m;
        }
    } else if ((u32)r < 13) {
        r = -0xcb20 - m;
    } else {
        r = (*(s32 *)&p->userGameInfo);
        if (r == 0) {
            r = -0xc350 - m;
        } else if ((*(UnkBits_0206fa00 *)&p->unk_0b).hi == 1) {
            r = -0xcddc - m;
        } else if (r == -1) {
            r = -0xcb84 - m;
        } else if (r == -2) {
            r = -0xcbe8 - m;
        } else if (r == -3) {
            r = -0xcc4c - m;
        } else if (r == -4) {
            r = -0xcf08 - m;
        } else if (r == -5) {
            r = -0xcf6c - m;
        } else if (r == -6) {
            r = -0xcfd0 - m;
        }
    }
    return r;
}

#pragma thumb reset

