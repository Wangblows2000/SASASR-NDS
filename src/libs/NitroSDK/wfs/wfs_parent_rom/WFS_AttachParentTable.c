#include <nitro/types.h>

typedef struct {
    void *ctx;
    void *(*alloc)(void *ctx, u32 size, u32 align);
    void (*free)(void *ctx, void *p);
} UnkAlloc_020dde40;

typedef struct {
    u8 _0[8];
    void *work;          /* 0x08 */
    void *cb;            /* 0x0c */
    u8 _10[0x470 - 0x10];
    UnkAlloc_020dde40 *allocator;  /* 0x470 */
} UnkObj_020dde40;

typedef struct {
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
} UnkWork_020dde40;

s32 FS_GetFileImageTop(const char *path);
s32 FS_GetFilePosition(const char *path);
void FS_InitFile(void *file);
BOOL FS_CreateFileFromRom(void *file, u32 a, u32 b);
void OS_Terminate(void);
void MI_InitCache(void *q, u32 n, void *buf, u32 size);
BOOL WFSi_RegisterParentTable(UnkObj_020dde40 *o, void *arg, u32 a, u32 b);
void OS_InitMessageQueue(void *a, void *b, u32 n);
void OS_CreateThread(void *t, void (*fn)(void *), void *arg, void *stack, u32 stackSize, u32 prio);
void OS_WakeupThreadDirect(void *t);
void WFSi_ReadRomDevice(void);
void WFSi_WriteRomDevice(void);
void WFSi_RomCacheHook(void);
void WFSi_RomCacheThread(void *arg);

#pragma thumb on
BOOL WFS_AttachParentTable(UnkObj_020dde40 *o, const char *path, BOOL flag) {
    BOOL ret = FALSE;
    UnkWork_020dde40 *w;
    u32 len;
    u32 arg;

    w = o->allocator->alloc(o->allocator->ctx, sizeof(UnkWork_020dde40), 0x20);
    if (w != NULL) {
        len = path ? FS_GetFileImageTop(path) + FS_GetFilePosition(path) : 0;
        arg = (path != NULL && !flag) ? len : 0;
        len = (path != NULL) ? len : 0;
        FS_InitFile(w->file);
        if (!FS_CreateFileFromRom(w->file, 0, 0x7fffffff)) {
            OS_Terminate();
        }
        w->self = w;
        w->fn8 = (void *)WFSi_ReadRomDevice;
        w->fnc = (void *)WFSi_WriteRomDevice;
        MI_InitCache(w->q, 0x400, w->buf, sizeof(w->buf));
        if (WFSi_RegisterParentTable(o, &w->self, arg, len)) {
            o->work = w;
            o->cb = (void *)WFSi_RomCacheHook;
            OS_InitMessageQueue(w->mtx, w->cv, 1);
            ret = TRUE;
            OS_CreateThread(w->thread, WFSi_RomCacheThread, w, (u8 *)w + sizeof(UnkWork_020dde40), 0x1000, 15);
            OS_WakeupThreadDirect(w->thread);
        } else {
            o->allocator->free(o->allocator->ctx, w);
        }
    }
    return ret;
}
#pragma thumb reset
