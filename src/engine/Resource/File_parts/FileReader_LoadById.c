#include <nitro/types.h>
#include "engine/Resource/File.h"
#include "engine/Memory/Heap.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/mi/mi_memory.h"

typedef struct Cfg_02005668 Cfg_02005668;

struct Cfg_02005668 {
    u8 f0;
    u8 f1;
};

void _ZdaPv(void *);
void *_Znam(s32);

#pragma thumb on

static inline void FreeData_02005668(Obj_02005668 *o)
{
    if (o->data != NULL) {
        _ZdaPv(o->data);
    }
    o->data = NULL;
    o->size = 0;
}

static inline void Close_02005668(Obj_02005668 *o)
{
    if ((*(Cfg_02005668 *)sFileSystem).f1) {
        if (o->u.buf != NULL) {
            Heap_FreeTemp((void *)2, o->u.buf);
            o->u.buf = NULL;
        }
    } else {
        if (o->u.flag) {
            o->u.flag = 0;
        }
    }
}

/* The size is returned from the file arm and again after the if: the compiler
 * merges both tails, which leaves the target's `b` to the next instruction. */
static inline u32 ReadSize_02005668(Obj_02005668 *o)
{
    u32 hdr;
    FSFile f;

    if ((*(Cfg_02005668 *)sFileSystem).f1) {
        MI_CpuCopy8(o->u.buf, &hdr, 4);
    } else {
        FS_InitFile((UnkStruct_020cb280 *)&f);
        FS_OpenFileFast(&f, o->path);
        FS_ReadFile(&f, &hdr, 4);
        return hdr >> 8;
    }
    return hdr >> 8;
}

BOOL FileReader_LoadById(Obj_02005668 *o, SpeechQueueEntry *path, BOOL term, BOOL comp)
{
    s32 size;
    s32 alloc;
    s32 r;

    FreeData_02005668(o);
    if (!FileReader_Open((Obj_02005374 *)o, path)) {
        return FALSE;
    }
    if (comp) {
        size = ReadSize_02005668(o);
        o->data = _Znam(term ? size + 1 : size);
        if (o->data == NULL) {
            Close_02005668(o);
            return FALSE;
        }
        r = FileReader_ReadCompressed((Obj_0200551c *)o, o->data, size);
        if (r < 0) {
            FreeData_02005668(o);
            Close_02005668(o);
            return FALSE;
        }
        o->size = r;
        if (term) {
            o->data[size] = 0;
        }
        Close_02005668(o);
    } else {
        size = o->len;
        alloc = term ? size + 1 : size;
        o->data = _Znam(alloc);
        FileReader_Read((UnkStruct_02005468 *)o, o->data, size);
        if (term) {
            o->data[size] = 0;
        }
        o->size = alloc;
        Close_02005668(o);
    }
    return TRUE;
}

#pragma thumb reset
