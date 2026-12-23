#include <nitro/types.h>
#include "engine/Resource/File.h"
#include "engine/Memory/Heap.h"
#include "game/Loading/LoadingScreen.h"
#include "libs/NitroSDK/fs/fs_api.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/fs/fs_rom.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/mi/mi_uncomp_stream.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

typedef struct Cfg_02005374 Cfg_02005374;
typedef struct Cfg_0200551c Cfg_0200551c;
typedef struct Ctx_0200551c Ctx_0200551c;

struct Cfg_02005374 {
    u8 f0;
    u8 f1;
};

struct Ctx_0200551c {
    u8 data[0x14];
};

struct Cfg_0200551c {
    u8 f0;
    u8 f1;
};

#pragma thumb on

void *_Znam(u32 size);

static inline u16 EnableIrq(void) {
    u16 prev = *(vu16 *)DSREG(0x04000208);
    *(vu16 *)DSREG(0x04000208) = 1;
    return prev;
}

static inline BOOL IsMode2(void) {
    BOOL r = TRUE;
    if (*(u16 *)DSSHARED(0x02fffc40) != 2) {
        r = FALSE;
    }
    return r;
}

void FileSystem_Init(void) {
    u32 size;

    if (sFileSystem[0]) {
        return;
    }
    sFileSystem[0] = 1;
    sFileSystem[1] = IsMode2() ? 1 : 0;
    (void)EnableIrq();
    FS_Init(2);
    if (!IsMode2()) {
        size = ((u32 (*)(void *, u32))FS_TryLoadTable)(NULL, 0);
        ((u32 (*)(void *, u32))FS_TryLoadTable)(_Znam(size), size);
    }
}

static inline BOOL OpenFile(FSFile *f, const char *path) {
    return ((BOOL (*)(FSFile *, const char *))FS_OpenFile)(f, path) ? TRUE : FALSE;
}

BOOL FileSystem_Exists(const char *path) {
    FSFile f;

    FS_InitFile((UnkStruct_020cb280 *)&f);
    if (!OpenFile(&f, path)) {
        return FALSE;
    }
    FS_CloseFile((s32)&f);
    return TRUE;
}

void *FileReader_ctor(u8 *p0) {
    *(u32 *)p0 = -1;
    *(u32 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    *(u8 *)((u8 *)p0 + 0xc) = 0;
    *(u32 *)((u8 *)p0 + 0x10) = 0;
    *(u32 *)((u8 *)p0 + 0x18) = 0;
    return p0;
}

void _ZdaPv(void *p);

UnkStruct_02005334 *FileReader_dtor(UnkStruct_02005334 *self) {
    if (sFileSystem[1]) {
        if (self->unkC.ptr != NULL) {
            Heap_FreeTemp((void *)2, self->unkC.ptr);
            self->unkC.ptr = NULL;
        }
    } else if (self->unkC.flag) {
        self->unkC.flag = 0;
    }
    if (self->unk4 != NULL) {
        _ZdaPv(self->unk4);
    }
    self->unk4 = NULL;
    self->unk8 = 0;
    return self;
}

static inline void Release_02005374(Obj_02005374 *o)
{
    if ((*(Cfg_02005374 *)sFileSystem).f1) {
        if (o->u.buf != NULL) {
            Heap_FreeTemp((void *)2, o->u.buf);
            o->u.buf = NULL;
        }
    } else {
        if (o->u.flag) {
            o->u.flag = 0;
        }
    }
    o->len = -1;
}

static inline BOOL Open_02005374(FSFile *f, SpeechQueueEntry *path)
{
    return (BOOL)(FS_OpenFileFast(f, *path) ? TRUE : FALSE);
}

BOOL FileReader_Open(Obj_02005374 *o, SpeechQueueEntry *path)
{
    FSFile f;

    if (LoadingScreen_IsActive()) {
        LoadingScreen_UpdateSound();
    }
    Release_02005374(o);
    FS_InitFile((UnkStruct_020cb280 *)&f);
    if (!Open_02005374(&f, path)) {
        return FALSE;
    }
    o->len = ((s32 (*)(FSFile *))FS_GetLength)(&f);
    if (o->len < 0) {
        Release_02005374(o);
        return FALSE;
    }
    if ((*(Cfg_02005374 *)sFileSystem).f1) {
        o->f10 = o->len + 1;
        o->f18 = 0;
        o->u.buf = Heap_AllocTemp(2, (o->f10 + 3) & ~3);
        FS_ReadFile(&f, o->u.buf, o->len);
        o->u.buf[o->len] = 0;
    } else {
        o->f18 = 0;
        o->u.flag = 1;
        o->f10 = (s32)path->archive;
        o->f14 = path->fileId;
    }
    FS_CloseFile((s32)&f);
    return TRUE;
}

s32 FileReader_Read(UnkStruct_02005468 *self, void *dst, s32 len) {
    FSFile f;
    s32 rem;

    if (len <= 0 || dst == NULL) {
        return -(len != 0);
    }
    if (sFileSystem[1] != 0) {
        if (self->unkC.buf == NULL) {
            return -1;
        }
        rem = self->size - self->pos;
        if (len > rem) {
            len = rem;
        }
        if ((self->pos & 3) == 0 && (len & 3) == 0) {
            MIi_CpuCopy32(self->unkC.buf + self->pos, dst, len);
        } else {
            MI_CpuCopy8(self->unkC.buf + self->pos, dst, len);
        }
        return len;
    }
    if (self->unkC.flag == 0) {
        return -1;
    }
    FS_InitFile((UnkStruct_020cb280 *)&f);
    FS_OpenFileFast(&f, self->fileId);
    FS_SeekFile(&f, self->pos, 0);
    len = FS_ReadFile(&f, dst, len);
    FS_CloseFile((s32)&f);
    return len;
}

s32 FileReader_ReadCompressed(Obj_0200551c *o, void *dst, s32 n)
{
    FSFile f;
    Ctx_0200551c cm;
    Ctx_0200551c cf;
    u8 buf[0x40];
    u32 hm;
    u32 hf;
    s32 k;

    if (n <= 0 || dst == NULL) {
        return -(n != 0);
    }
    if ((*(Cfg_0200551c *)sFileSystem).f1) {
        if (o->u.buf == NULL) {
            return -1;
        }
        MI_CpuCopy8(o->u.buf, &hm, 4);
        o->pos += 4;
        MI_InitUncompContextLZ((u8 *)&cm, (s32)dst, (u8 *)&hm);
        for (;;) {
            k = 0x40;
            if (o->len - o->pos < 0x40) {
                k = o->len - o->pos;
            }
            if (k <= 0) {
                OS_Terminate();
            }
            if (MI_ReadUncompLZ8(&cm, o->u.buf + o->pos, k) == 0) {
                o->pos += k;
                break;
            }
            o->pos += k;
        }
        return hm >> 8;
    } else {
        if (o->u.flag == 0) {
            return -1;
        }
        FS_InitFile((UnkStruct_020cb280 *)&f);
        FS_OpenFileFast(&f, o->path);
        FS_ReadFile(&f, &hf, 4);
        MI_InitUncompContextLZ((u8 *)&cf, (s32)dst, (u8 *)&hf);
        do {
            k = FS_ReadFile(&f, buf, 0x40);
            if (k <= 0) {
                OS_Terminate();
            }
        } while (MI_ReadUncompLZ8(&cf, buf, k) != 0);
        FS_CloseFile((s32)&f);
        return hf >> 8;
    }
}

void FileReader_Close(UnkStruct_02005620 *self) {
    if (sFileSystem[1]) {
        if (self->unkC.ptr != NULL) {
            Heap_FreeTemp((void *)2, self->unkC.ptr);
            self->unkC.ptr = NULL;
        }
    } else if (self->unkC.flag) {
        self->unkC.flag = 0;
    }
}

#pragma thumb reset

