#include <nitro/types.h>

typedef struct UnkSub_020ddbf8 {
    u32 f0;
    u8 *buf;    /* 0x4 */
} UnkSub_020ddbf8;

typedef struct UnkObj_020ddbf8 {
    u8 pad000[0xc];
    u32 active : 1; /* 0x00c */
    u32 rest : 31;
    u8 pad010[0xa30 - 0x10];
    UnkSub_020ddbf8 sub; /* 0xa30 */
} UnkObj_020ddbf8;

typedef struct UnkReq_020ddbf8 {
    u8 pad00[8];
    u32 id;     /* 0x08 */
    u8 pad0c[0x2c - 0xc];
    u32 f2c;    /* 0x2c */
    u32 f30;    /* 0x30 */
    u32 f34;    /* 0x34 */
    u32 f38;    /* 0x38 */
} UnkReq_020ddbf8;

UnkObj_020ddbf8 *FS_GetArchiveBase(u32 id);
void WFSi_ReadRomAsync(UnkObj_020ddbf8 *p, u32 a, u32 b, u32 c, void *cb, void *arg);
void WFSi_OnRomReadDone(void);

#pragma thumb on

static inline UnkSub_020ddbf8 *GetSub_020ddbf8(UnkObj_020ddbf8 *o) {
    return o->active ? &o->sub : NULL;
}

s32 WFSi_RomArchiveProc(UnkReq_020ddbf8 *r, u32 cmd) {
    s32 ret = 5;
    switch (cmd) {
    case 0: {
        u32 a = r->f30;
        u32 b;
        u32 c = r->f38;
        b = r->f2c;
        UnkObj_020ddbf8 *o;
        if (c == 0) {
            ret = 0;
            break;
        }
        o = FS_GetArchiveBase(r->id);
        if (GetSub_020ddbf8(o) != NULL) {
            WFSi_ReadRomAsync(o, a, b, c, WFSi_OnRomReadDone, r);
            ret = 0x100;
        }
        break;
    }
    case 1:
        ret = 4;
        break;
    default:
        ret = 0x102;
        break;
    }
    return ret;
}

#pragma thumb reset
