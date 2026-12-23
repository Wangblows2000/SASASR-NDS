#include <nitro/types.h>
#include "libs/DWC/ac/ac_main.h"
#include "libs/DWC/ac/ac_apkey.h"
#include "libs/DWC/ac/ac_callback.h"
#include "libs/DWC/ac/ac_cleanup.h"
#include "libs/DWC/ac/ac_connect.h"
#include "libs/DWC/ac/ac_error.h"
#include "libs/DWC/ac/ac_network.h"
#include "libs/DWC/ac/ac_search.h"
#include "libs/DWC/ac/ac_startup.h"
#include "libs/DWC/bm/dwc_backup.h"
#include "libs/DWC/wds/wds.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_cache.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/WCM/wcm_cpsif.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

typedef struct UnkBits2_0206efec UnkBits2_0206efec;
typedef struct UnkBits4_0206efec UnkBits4_0206efec;
typedef struct UnkStruct_0206f0ac UnkStruct_0206f0ac;
typedef struct UnkStruct_0211bf5c UnkStruct_0211bf5c;
typedef struct W23Blocks W23Blocks;
typedef struct W23Ctx W23Ctx;
typedef struct W60Blk10_0206ece4 W60Blk10_0206ece4;

struct W60Blk10_0206ece4 {
    u8 pad0[0xd0a];
    u8 fd0a;           /* 0xd0a */
    struct { u8 v : 2; } fd0b; /* 0xd0b */
    struct {
        u8 mode : 4;   /* 0xd0c */
        u8 b4 : 1;
        u8 b5 : 1;
    } m;
    u8 padd0d[0xd18 - 0xd0d];
    u32 fd18;          /* 0xd18 */
    u8 fd1c;           /* 0xd1c */
};

struct UnkStruct_0211bf5c {
    u8 pad[0xc];
    u8 *cur;
};

struct UnkBits2_0206efec {
    u8 lo : 2;
    u8 hi : 6;
};

struct UnkBits4_0206efec {
    u8 lo : 4;
    u8 hi : 4;
};

typedef s32 (*UnkCb_0206f0ac)(s32 a, s32 b);

struct UnkStruct_0206f0ac {
    UnkCb_0206f0ac cb;
    u8 pad[4];
    u8 flags;
};

struct W23Ctx {
    W23AllocFn alloc;  /* 0x00 */
    W23FreeFn free;    /* 0x04 */
    u8 flags;          /* 0x08 */
    u8 state;          /* 0x09 */
    u8 sub;            /* 0x0a */
};

struct W23Blocks {
    u8 *blk2;  /* 0x00 mask 2 */
    u8 *blk4;  /* 0x04 mask 4 */
    u8 *blk8;  /* 0x08 mask 8 */
    u8 *cur;   /* 0x0c mask 1 */
    u8 *blk10; /* 0x10 mask 0x10 */
};

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

BOOL DWC_AC_Create(W60Param_0206ece4 *p) {
    s32 one = 1;
    DWCiAcControl *c;
    W60Blk10_0206ece4 *b;
    SpotScan *b8;
    s32 r;

    (*(DWCiAcMemory *)sMemory_ac_main).control = p->alloc(1, 0xcc);
    MIi_CpuClear32(0, (*(DWCiAcMemory *)sMemory_ac_main).control, 0xcc);
    c = (DWCiAcControl *)(*(DWCiAcMemory *)sMemory_ac_main).control;
    c->alloc = p->alloc;
    c->free = p->free;
    c->state = one;
    c->furthestState = one;
    c->allocatedBlocks = one;
    (*(DWCiAcMemory *)sMemory_ac_main).search = (DWCiAcSearch *)DWCi_AC_AllocMemory(0x10, 0xd28);
    (*(DWCiAcMemory *)sMemory_ac_main).wcmWork = (void *)DWCi_AC_AllocMemory(2, 0x2300);
    (*(DWCiAcMemory *)sMemory_ac_main).soc = (SOCConfig *)DWCi_AC_AllocMemory(4, 0x58);
    (*(DWCiAcMemory *)sMemory_ac_main).netcheck = (DWCNetcheckParam *)DWCi_AC_AllocMemory(8, 0xc);
    MIi_CpuClear32(0, (*(DWCiAcMemory *)sMemory_ac_main).search, 0xd28);
    MIi_CpuClear32(0, (*(DWCiAcMemory *)sMemory_ac_main).wcmWork, 0x2300);
    MIi_CpuClear32(0, (*(DWCiAcMemory *)sMemory_ac_main).soc, 0x58);
    MIi_CpuClear32(0, (*(DWCiAcMemory *)sMemory_ac_main).netcheck, 0xc);
    b = (W60Blk10_0206ece4 *)(*(DWCiAcMemory *)sMemory_ac_main).search;
    b->fd0a = p->f8;
    b->fd0b.v = p->f9;
    b->fd18 = p->fc;
    b->fd1c = p->f10;
    b8 = (SpotScan *)(*(DWCiAcMemory *)sMemory_ac_main).netcheck;
    b8->result = (SpotScanResult *)p->alloc;
    b8->wdsWork = (WdsWork *)p->free;
    b8->state = 0;
    b->m.mode = p->fa;
    b->m.b4 = p->fb.lo;
    b->m.b5 = p->fb.hi;
    ((void (*)(void))DWCi_BM_GetApInfo)();
    r = ((s32 (*)(void *, u32))WCM_Init)((*(DWCiAcMemory *)sMemory_ac_main).wcmWork, 0x2300);
    if (r == 1 || r > 4) {
        DWCi_AC_FreeAllMemory();
        return FALSE;
    }
    return one;
}

s32 DWC_AC_Process(void) {
    u32 st = DWCi_AC_GetState();
    if (st == 1) {
        if (DWCi_AC_unk_0206f3d0() != 0) {
            if (DWCi_AC_unk_0206f3d4() != 0) {
                st = DWCi_AC_ProcessStartup();
            } else {
                DWCi_AC_SetError(8);
                st = DWCi_AC_ProcessError();
            }
        } else {
            DWCi_AC_SetError(7);
            st = DWCi_AC_ProcessError();
        }
    } else if (st < 7) {
        u32 irq = OS_DisableInterrupts();
        st = DWCi_AC_ProcessSearch();
        ((void (*)(s32))DWCi_AC_SetState)(st);
        OS_RestoreInterrupts(irq);
    } else if (st < 9) {
        st = DWCi_AC_ProcessConnect();
    } else if (st < 10) {
        st = DWCi_AC_ProcessDisconnect();
    } else if (st < 0x10) {
        st = DWCi_AC_ProcessNetwork();
    } else if (st == 0x11) {
        st = DWCi_AC_ProcessError();
    }
    ((void (*)(s32))DWCi_AC_SetState)(st);
    if (st == 0x10) {
        s32 r = DWCi_AC_CheckDuplicateAp();
        DWCi_AC_FreeWorkMemory();
        return r;
    }
    if (st == 0x12) {
        DWCi_AC_FreeWorkMemory();
        return -1;
    }
    return 0;
}

s32 DWC_AC_GetStatus(void) {
    u32 st = DWCi_AC_GetState();
    if (st <= 1) {
        return 0;
    }
    if (st < 7) {
        return 1;
    }
    if (st == 9) {
        return 4;
    }
    if (st < 10) {
        return 2;
    }
    if (st == 11) {
        return 4;
    }
    if (st < 0x10) {
        return 3;
    }
    if (st == 0x10) {
        return 5;
    }
    if (st == 0x11) {
        return 4;
    }
    return DWCi_AC_GetErrorCode();
}

u8 DWC_AC_GetApType(void) {
    u8 r = 0xff;
    u32 st = DWCi_AC_GetState();
    if (st >= 10 && st <= 0x10) {
        r = (*(UnkStruct_0211bf5c *)sMemory_ac_main).cur[0x17];
    }
    return r;
}

BOOL DWC_AC_GetApSpotInfo(void *dst) {
    BOOL r = FALSE;
    u32 st = DWCi_AC_GetState();
    if (st >= 10 && st <= 0x10) {
        u8 *p = (*(UnkStruct_0211bf5c *)sMemory_ac_main).cur;
        if (p[0x17] == 4 || p[0x17] == 8) {
            MI_CpuCopy8(p + 0x18, dst, 10);
            r = TRUE;
        }
    }
    return r;
}

s32 DWC_AC_GetApWepMode(void) {
    s32 t0 = DWCi_AC_GetMemory(1);
    return *(u8 *)(t0 + 0x23);
}

BOOL DWC_AC_Destroy(void) {
    u8 st = DWCi_AC_GetState();
    u8 cur = *(volatile u8 *)&st;
    if (cur == 0 || cur == 0x12) {
        DWCi_AC_FreeAllMemory();
        return TRUE;
    }
    DWCi_AC_CleanupStep(&st);
    DWCi_AC_SetState(st);
    return FALSE;
}

void DWC_AC_SetSpecifyApEx(const u8 *name, void *b, s32 c, s32 unused, const void *key, s32 mode) {
    u8 *p = (u8 *)DWCi_AC_GetMemory(1);
    DWCi_AC_GetMemory(0x10);
    if (key != NULL) {
        MI_CpuCopy8(key, p + 0x18, 10);
    } else {
        MI_CpuFill8(p + 0x18, 0, 10);
    }
    p[0x22] = mode;
    DWC_AC_SetSpecifyAp(name, b, c);
}

void DWC_AC_SetSpecifyAp(const u8 *name, const void *key, s32 type) {
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    s32 i;
    u32 n;
    ((UnkBits4_0206efec *)(o + 0xd0c))->lo = 1;
    MI_CpuFill8(o, 0, 0xf0);
    for (i = 0; i < 0x20; i++) {
        if (name[i] == 0) {
            break;
        }
        o[0x40 + i] = name[i];
    }
    if (key == NULL || type == 0) {
        ((UnkBits2_0206efec *)(o + 0xe6))->lo = 0;
        return;
    }
    if (type == 1) {
        n = 5;
    } else if (type == 2) {
        n = 0xd;
    } else {
        n = 0x10;
    }
    MI_CpuCopy8(key, o + 0x80, n);
    ((UnkBits2_0206efec *)(o + 0xe6))->lo = (u8)type;
}

void DWCi_AC_InsertApInfo(s32 p0, s32 p1) {
    s32 t0 = DWCi_AC_GetMemory(0x10);
    MIi_CpuCopy32((const void *)p1, (void *)(t0 + ((s32)p0 << 8)), 0xf0);
}

void DWCi_AC_unk_0206f094(void) {
    s32 t0 = DWCi_AC_GetMemory(0x10);
    *(u8 *)((u8 *)t0 + 0xd0c) = (*(u8 *)((u8 *)t0 + 0xd0c) & ~0x80);
}

s32 DWCi_AC_AllocMemory(s32 mask, s32 arg) {
    s32 one = 1;
    UnkStruct_0206f0ac *p = (UnkStruct_0206f0ac *)DWCi_AC_GetMemory(1);
    if (!(p->flags & mask)) {
        p->flags |= (u8)mask;
        return p->cb(one, arg);
    }
    return 0;
}

void DWCi_AC_FreeMemory(s32 p0, s32 p1, s32 p2) {
    s32 t0 = DWCi_AC_GetMemory(1);
    if (t0 != 0) {
        s32 t1 = *(u8 *)((u8 *)t0 + 0x8);
        if ((*(u8 *)((u8 *)t0 + 0x8) & (s32)p0) != 0) {
            *(u8 *)((u8 *)t0 + 0x8) = (t1 & ((u32)(~(s32)p0 << 0x18) >> 0x18));
            ((s32 (*)())*(u32 *)((u8 *)t0 + 0x4))(1, p1, p2);
            if ((s32)p0 == 1) {
                *(u32 *)((u8 *)sMemory_ac_main + 0xc) = 0;
            }
        }
    }
}

#pragma thumb reset

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

void DWCi_AC_FreeAllMemory(void) {
    s32 one = 1;
    W23Ctx *p = (W23Ctx *)DWCi_AC_GetMemory(1);
    if (p != NULL) {
        if (p->flags & 0x10) {
            void *q = (void *)DWCi_AC_GetMemory(0x10);
            p->flags &= 0xef;
            p->free(one, q, 0xd28);
        }
        if (p->flags & 8) {
            void *q = (void *)DWCi_AC_GetMemory(8);
            p->flags &= 0xf7;
            p->free(1, q, 0xc);
        }
        if (p->flags & 4) {
            void *q = (void *)DWCi_AC_GetMemory(4);
            p->flags &= 0xfb;
            p->free(1, q, 0x58);
        }
        if (p->flags & 2) {
            void *q = (void *)DWCi_AC_GetMemory(2);
            p->flags &= 0xfd;
            p->free(1, q, 0x2300);
        }
        if (p->flags & 1) {
            p->flags &= 0xfe;
            p->free(1, p, 0xcc);
            (*(DWCiAcMemory *)sMemory_ac_main).control = NULL;
        }
    }
}

s32 DWCi_AC_GetMemory(s32 p0) {
    if ((1 & (s32)p0) != 0) {
        return *(u32 *)((u8 *)sMemory_ac_main + 0xc);
    }
    if ((2 & (s32)p0) != 0) {
        return *(u32 *)sMemory_ac_main;
    }
    if ((4 & (s32)p0) != 0) {
        return *(u32 *)((u8 *)sMemory_ac_main + 0x4);
    }
    if ((8 & (s32)p0) != 0) {
        return *(u32 *)((u8 *)sMemory_ac_main + 0x8);
    }
    if (((s32)p0 & 0x10) != 0) {
        return *(u32 *)((u8 *)sMemory_ac_main + 0x10);
    }
    return 0;
}

#pragma thumb reset

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

void DWCi_AC_SetState(u8 st) {
    u8 *p = (u8 *)DWCi_AC_GetMemory(1);
    u8 *o = (u8 *)DWCi_AC_GetMemory(0x10);
    p[9] = st;
    if (st < 0x10 && st > p[0x16]) {
        p[0x16] = st;
        if (st > 7) {
            p[0x15] = DWCi_AC_ToPublicApType(o[0xd0d]);
            p[0x14] = (o + o[0xd13] * 4)[0x444];
        }
    }
}

s32 DWCi_AC_GetState(void) {
    s32 t0 = *(u32 *)((u8 *)sMemory_ac_main + 0xc);
    s32 v1 = t0;
    if (t0 != 0) {
        v1 = *(u8 *)((u8 *)v1 + 0x9);
    } else {
        v1 = 0;
    }
    return ((u32)(v1 << 0x18) >> 0x18);
}

void DWCi_AC_SetError(s32 p0) {
    s32 t0 = DWCi_AC_GetMemory(1);
    *(u32 *)((u8 *)t0 + 0xc) = p0;
    s32 t1 = DWCi_AC_GetState();
    *(u8 *)((u8 *)t0 + 0xa) = t1;
}

s32 DWCi_AC_GetError(void) {
    return *(u32 *)((u8 *)*(u32 *)((u8 *)sMemory_ac_main + 0xc) + 0xc);
}

#pragma thumb reset

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

void DWCi_AC_SaveConnectedApType(u8 v) {
    u8 m = (*(W23Blocks *)sMemory_ac_main).cur[0x22];
    void *s;
    s32 i;
    u8 *cur;
    if (m == 0) {
        m = ((u8 (*)(u8))DWCi_AC_ToPublicApType)(v);
    }
    (*(W23Blocks *)sMemory_ac_main).cur[0x17] = m;
    s = WCM_GetApEssid(0);
    if (s != NULL) {
        DC_InvalidateRange(s, 0x20);
        DWCi_AC_GetShopSpotInfo(s, (*(W23Blocks *)sMemory_ac_main).cur + 0x18);
    }
    cur = (*(W23Blocks *)sMemory_ac_main).cur;
    for (i = 0; i < 10; i++) {
        s8 c = ((s8 *)cur)[0x18 + i];
        if (c < 0x20 || c > 0x7e) {
            MI_CpuFill8(cur + 0x18, 0, 10);
            return;
        }
    }
}

void DWCi_AC_SaveWepMode(s32 p0) {
    s32 t0 = DWCi_AC_GetMemory(1);
    s32 t1 = DWCi_AC_GetMemory(0x10);
    s32 t2 = DWCi_AC_ToPublicApType(p0);
    *(u8 *)(t0 + 0x23) = ((u32)(*(u8 *)((t1 + (t2 << 8)) + 0xe6) << 0x1e) >> 0x1e);
}

s32 DWCi_AC_ToPublicApType(s32 p0) {
    s32 v0 = (s32)p0;
    if ((u32)(s32)p0 > (u32)2) {
        v0 = ((u32)((v0 - 0x3) << 0x18) >> 0x18);
    }
    return v0;
}

void DWCi_AC_FreeWorkMemory(void) {
    DWCi_AC_FreeMemory(8, *(u32 *)((u8 *)sMemory_ac_main + 0x8), 0xc);
    DWCi_AC_FreeMemory(0x10, *(u32 *)((u8 *)sMemory_ac_main + 0x10), 0xd28);
}

#pragma thumb reset

/* Object returned by DWCi_AC_GetMemory(1): allocator callbacks + state. */

/* sMemory_ac_main: block pointers, indexed by DWCi_AC_GetMemory mask. */

#pragma thumb on

s32 DWCi_AC_CheckDuplicateAp(void) {
    u8 i;
    u8 *o = (u8 *)(*(DWCiAcMemory *)sMemory_ac_main).search;
    u8 *base = o + 0x474;
    u8 sel = o[0xd13];
    s32 off = sel * 0xc0;
    u8 n;
    if (o[0xd0d] >= 6) {
        return 1;
    }
    n = o[0xd12];
    for (i = 0; i < n; i++) {
        if (i != sel && o[i * 4 + 0x445] < 6) {
            if (strncmp(base + off, base + i * 0xc0, *(u16 *)(o + i * 0xc0 + 0x47a)) == 0) {
                return 2;
            }
        }
    }
    return 1;
}

s32 DWCi_AC_unk_0206f3d0(void) {
    return 1;
}

s32 DWCi_AC_unk_0206f3d4(void) {
    return 1;
}

#pragma thumb reset

