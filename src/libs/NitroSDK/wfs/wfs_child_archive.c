#include <nitro/types.h>
#include "libs/NitroSDK/wfs/wfs_child_archive.h"
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/fs/fs_overlay.h"
#include "libs/NitroSDK/fs/fs_romfat.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/wfs/types.h"
#include "libs/NitroSDK/wfs/wfs_child.h"

typedef struct UnkObj_020ddbf8 UnkObj_020ddbf8;
typedef struct UnkStruct_020ddba4 UnkStruct_020ddba4;
typedef struct UnkSub_020ddba4 UnkSub_020ddba4;
typedef struct UnkSub_020ddbf8 UnkSub_020ddbf8;

struct UnkSub_020ddba4 {
    u32 f0;
    u8 *buf;    /* 0x4 */
};

struct UnkStruct_020ddba4 {
    u8 pad000[0xc];
    u32 active : 1; /* 0x00c */
    u32 rest : 31;
    u8 pad010[0xa30 - 0x10];
    UnkSub_020ddba4 sub; /* 0xa30 */
};

struct UnkSub_020ddbf8 {
    u32 f0;
    u8 *buf;    /* 0x4 */
};

struct UnkObj_020ddbf8 {
    u8 pad000[0xc];
    u32 active : 1; /* 0x00c */
    u32 rest : 31;
    u8 pad010[0xa30 - 0x10];
    UnkSub_020ddbf8 sub; /* 0xa30 */
};

#pragma thumb on

static inline UnkSub_020ddba4 *GetSub_020ddba4(UnkStruct_020ddba4 *o) {
    return o->active ? &o->sub : NULL;
}

s32 WFSi_ReadTableCallback(u32 id, void *dst, u32 off, u32 n) {
    s32 ret = 5;
    UnkSub_020ddba4 *s = GetSub_020ddba4((UnkStruct_020ddba4 *)FS_GetArchiveBase((u8 *)id));
    if (s != NULL) {
        MI_CpuCopy8(s->buf + off, dst, n);
        ret = 0;
    }
    return ret;
}

void WFSi_OnRomReadDone(s32 p0, s32 p1, u8 *p2) {
    s32 v0 = 5;
    if ((s32)p1 != 0) {
        *(u32 *)((u8 *)p2 + 0x2c) = (*(u32 *)((u8 *)p2 + 0x2c) + *(u32 *)((u8 *)p2 + 0x38));
        v0 = 0;
    }
    ((s32 (*)())FS_NotifyArchiveAsyncEnd)(*(u32 *)((u8 *)p2 + 0x8), v0, p2);
}

static inline UnkSub_020ddbf8 *GetSub_020ddbf8(UnkObj_020ddbf8 *o) {
    return o->active ? &o->sub : NULL;
}

s32 WFSi_RomArchiveProc(WMCommandBuffer *r, u32 cmd) {
    s32 ret = 5;
    switch (cmd) {
    case 0: {
        u32 a = r->args[11];
        u32 b;
        u32 c = r->args[13];
        b = r->args[10];
        UnkObj_020ddbf8 *o;
        if (c == 0) {
            ret = 0;
            break;
        }
        o = (UnkObj_020ddbf8 *)FS_GetArchiveBase((u8 *)r->args[1]);
        if (GetSub_020ddbf8(o) != NULL) {
            WFSi_ReadRomAsync((UnkStruct_020ddb68 *)o, a, b, c, (u32)WFSi_OnRomReadDone, (u32)r);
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

s32 WFSi_EndedArchiveProc(void *p, u32 code) {
    s32 ret = 0x102;
    if (code != 8 && !(code >= 9 && code < 13)) {
        if (sIsAccessAfterEnd_wfs_child_archive == 0) {
            sIsAccessAfterEnd_wfs_child_archive = 1;
        }
        ret = 5;
    }
    return ret;
}

void WFSi_DetachRomArchive(void) {
    s32 t0 = (s32)FS_FindArchive(data_02113d10, (const char *)3);
    ((s32 (*)())FS_SuspendArchive)();
    FS_SetArchiveProc((FSArchive *)t0, (u32)WFSi_EndedArchiveProc, -1);
    FS_ResumeArchive((FSArchive *)t0);
}

static inline WFSTable *GetSub_020ddcb0(UnkStruct_020ddcb0 *o) {
    return o->active ? &o->sub : NULL;
}

static inline BOOL IsBusy_020ddcb0(FSArchive *m) {
    return (BOOL)((m->flag & 2) ? 1 : 0);
}

void WFS_ReplaceRomArchive(UnkStruct_020ddcb0 *p) {
    WFSTable *s = GetSub_020ddcb0(p);
    if (s != NULL) {
        FSArchive *m = FS_FindArchive(data_02113d10, (const char *)3);
        if (IsBusy_020ddcb0(m)) {
            ((void (*)(FSArchive *))FS_UnloadArchive)(m);
        }
        FS_SetArchiveProc(m, (s32)WFSi_RomArchiveProc, -1);
        p->fa74 = WFSi_DetachRomArchive;
        FS_LoadArchive((u8 *)m, (u32)p, s->section[0].offset, s->section[0].length, s->section[1].offset, s->section[1].length, WFSi_ReadTableCallback, 0);
        FS_AttachOverlayTable(0, s->buffer + s->section[2].offset, s->section[2].length);
        FS_AttachOverlayTable(1, s->buffer + s->section[3].offset, s->section[3].length);
    }
}

#pragma thumb reset

