#include <nitro/types.h>
#include "libs/NitroSDK/wfs/wfs_parent_rom.h"
#include "libs/NitroSDK/card/card_common.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/fs/fs_rom.h"
#include "libs/NitroSDK/fs/fs_romfat.h"
#include "libs/NitroSDK/mi/mi_cache.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_message.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSDK/os/os_thread.h"
#include "libs/NitroSDK/wfs/wfs_child.h"
#include "libs/NitroSDK/wfs/wfs_parent.h"

typedef struct UnkWork_020dde40 UnkWork_020dde40;

struct UnkWork_020dde40 {
    u8 _0[4];
    void *self;          /* 0x04 */
    void *fn8;           /* 0x08 */
    void *fnc;           /* 0x0c */
    u8 file[0x58 - 0x10];
    u8 q[0x74 - 0x58];
    u8 buf[0x2060];
    u8 mtx[0x20];        /* 0x20d4 */
    u8 cv[4];            /* 0x20f4 */
    u8 thread[0x10c0];   /* 0x20f8 */
};

#pragma thumb on

u32 WFSi_ReadRomDevice(u8 *p, void *dst, u32 off, u32 n) {
    if (off < 8) {
        u8 *b = (u8 *)CARD_GetOwnRomHeader();
        u32 max = 0x160 - off;
        if (n > max) {
            n = max;
        }
        MI_CpuCopy8(b + off, dst, n);
    } else {
        if (off < 0x8000) {
            u32 lim = 0x8000 - off;
            u32 k = n;
            if (n > lim) {
                k = lim;
            }
            MI_CpuFill8(dst, 0, n);
            off += k;
            n -= k;
        }
        if (n != 0) {
            FS_SeekFile((FSFile *)(p + 0x10), off, 0);
            FS_ReadFile((FSFile *)(p + 0x10), dst, n);
        }
    }
    return n;
}

s32 WFSi_WriteRomDevice(void) {
    return -1;
}

void WFSi_RomCacheThread(u8 *p) {
    for (;;) {
        void *msg = NULL;
        OS_ReceiveMessage((OSMessageQueue *)(p + 0x20d4), &msg, 1);
        if (msg == NULL) {
            break;
        }
        MI_LoadCache((MICache *)(p + 0x58), (UnkCb_020d61b4 *)(p + 4));
    }
}

void WFSi_RomCacheHook(s32 p0, u8 *p1) {
    if ((s32)p1 == 0) {
        OS_SendMessage((OSMessageQueue *)((u8 *)p0 + 0x20d4), 0, 1);
        OS_JoinThread((OSThread *)((u8 *)p0 + 0x20f8));
        FS_CloseFile((s32)((u8 *)p0 + 0x10));
        return;
    }
    s32 t0 = MI_ReadCache((MICache *)((u8 *)p0 + 0x58), (u8 *)*(u32 *)((u8 *)p1 + 0x8), *(u32 *)p1, *(u32 *)((u8 *)p1 + 0x4));
    if (t0 == 0) {
        *(u32 *)((u8 *)p1 + 0x8) = 0;
        OS_SendMessage((OSMessageQueue *)((u8 *)p0 + 0x20d4), (void *)1, 0);
    }
}

BOOL WFS_AttachParentTable(WFSParentContext *o, const char *path, BOOL flag) {
    BOOL ret = FALSE;
    UnkWork_020dde40 *w;
    u32 len;
    u32 arg;

    w = o->allocator->alloc(o->allocator->userData, sizeof(UnkWork_020dde40), 0x20);
    if (w != NULL) {
        len = path ? FS_GetFileImageTop(path) + FS_GetFilePosition((FSFile *)path) : 0;
        arg = (path != NULL && !flag) ? len : 0;
        len = (path != NULL) ? len : 0;
        FS_InitFile((UnkStruct_020cb280 *)w->file);
        if (!((BOOL (*)(void *, u32, u32))FS_CreateFileFromRom)(w->file, 0, 0x7fffffff)) {
            OS_Terminate();
        }
        w->self = w;
        w->fn8 = (void *)WFSi_ReadRomDevice;
        w->fnc = (void *)((void (*)(void))WFSi_WriteRomDevice);
        MI_InitCache((UnkStruct_020d5f74 *)w->q, 0x400, w->buf, sizeof(w->buf));
        if (WFSi_RegisterParentTable(o, (u32)&w->self, arg, len)) {
            o->romReader = (WFSRomReader *)w;
            o->romHook = (void *)WFSi_RomCacheHook;
            OS_InitMessageQueue(w->mtx, (s32)w->cv, 1);
            ret = TRUE;
            ((void (*)(void *, void (*)(void *), void *, void *, u32, u32))OS_CreateThread)(w->thread, ((void (*)(void *))WFSi_RomCacheThread), w, (u8 *)w + sizeof(UnkWork_020dde40), 0x1000, 15);
            OS_WakeupThreadDirect(w->thread);
        } else {
            o->allocator->free(o->allocator->userData, w);
        }
    }
    return ret;
}
#pragma thumb reset

