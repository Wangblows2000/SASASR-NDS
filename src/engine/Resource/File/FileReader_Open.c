#include <nitro/types.h>

typedef struct {
    s32 a;
    s32 b;
} Path_02005374;

typedef struct {
    u8 data[0x48];
} File_02005374;

typedef struct {
    s32 len;
    u8 pad4[8];
    union {
        u8 *buf;
        u8 flag;
    } u;
    s32 f10;
    s32 f14;
    s32 f18;
} Obj_02005374;

typedef struct {
    u8 f0;
    u8 f1;
} Cfg_02005374;

extern Cfg_02005374 sFileSystem;

BOOL LoadingScreen_IsActive(void);
void LoadingScreen_UpdateSound(void);
void Heap_FreeTemp(s32, void *);
void *Heap_AllocTemp(s32, u32);
void FS_InitFile(File_02005374 *);
BOOL FS_OpenFileFast(File_02005374 *, Path_02005374);
s32 FS_GetLength(File_02005374 *);
void FS_ReadFile(File_02005374 *, void *, s32);
void FS_CloseFile(File_02005374 *);

#pragma thumb on

static inline void Release_02005374(Obj_02005374 *o)
{
    if (sFileSystem.f1) {
        if (o->u.buf != NULL) {
            Heap_FreeTemp(2, o->u.buf);
            o->u.buf = NULL;
        }
    } else {
        if (o->u.flag) {
            o->u.flag = 0;
        }
    }
    o->len = -1;
}

static inline BOOL Open_02005374(File_02005374 *f, Path_02005374 *path)
{
    return (BOOL)(FS_OpenFileFast(f, *path) ? TRUE : FALSE);
}

BOOL FileReader_Open(Obj_02005374 *o, Path_02005374 *path)
{
    File_02005374 f;

    if (LoadingScreen_IsActive()) {
        LoadingScreen_UpdateSound();
    }
    Release_02005374(o);
    FS_InitFile(&f);
    if (!Open_02005374(&f, path)) {
        return FALSE;
    }
    o->len = FS_GetLength(&f);
    if (o->len < 0) {
        Release_02005374(o);
        return FALSE;
    }
    if (sFileSystem.f1) {
        o->f10 = o->len + 1;
        o->f18 = 0;
        o->u.buf = Heap_AllocTemp(2, (o->f10 + 3) & ~3);
        FS_ReadFile(&f, o->u.buf, o->len);
        o->u.buf[o->len] = 0;
    } else {
        o->f18 = 0;
        o->u.flag = 1;
        o->f10 = path->a;
        o->f14 = path->b;
    }
    FS_CloseFile(&f);
    return TRUE;
}

#pragma thumb reset
