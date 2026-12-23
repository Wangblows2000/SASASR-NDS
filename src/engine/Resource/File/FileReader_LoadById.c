#include <nitro/types.h>

typedef struct {
    s32 a;
    s32 b;
} Path_02005668;

typedef struct {
    u8 data[0x48];
} File_02005668;

typedef struct {
    s32 len;
    u8 *data;
    s32 size;
    union {
        u8 *buf;
        u8 flag;
    } u;
    Path_02005668 path;
    s32 pos;
} Obj_02005668;

typedef struct {
    u8 f0;
    u8 f1;
} Cfg_02005668;

extern Cfg_02005668 sFileSystem;

void _ZdaPv(void *);
void *_Znam(s32);
void Heap_FreeTemp(s32, void *);
BOOL FileReader_Open(Obj_02005668 *, Path_02005668 *);
s32 FileReader_ReadCompressed(Obj_02005668 *, void *, s32);
void FileReader_Read(Obj_02005668 *, void *, s32);
void MI_CpuCopy8(const void *, void *, u32);
void FS_InitFile(File_02005668 *);
BOOL FS_OpenFileFast(File_02005668 *, Path_02005668);
s32 FS_ReadFile(File_02005668 *, void *, s32);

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
}

/* The size is returned from the file arm and again after the if: the compiler
 * merges both tails, which leaves the target's `b` to the next instruction. */
static inline u32 ReadSize_02005668(Obj_02005668 *o)
{
    u32 hdr;
    File_02005668 f;

    if (sFileSystem.f1) {
        MI_CpuCopy8(o->u.buf, &hdr, 4);
    } else {
        FS_InitFile(&f);
        FS_OpenFileFast(&f, o->path);
        FS_ReadFile(&f, &hdr, 4);
        return hdr >> 8;
    }
    return hdr >> 8;
}

BOOL FileReader_LoadById(Obj_02005668 *o, Path_02005668 *path, BOOL term, BOOL comp)
{
    s32 size;
    s32 alloc;
    s32 r;

    FreeData_02005668(o);
    if (!FileReader_Open(o, path)) {
        return FALSE;
    }
    if (comp) {
        size = ReadSize_02005668(o);
        o->data = _Znam(term ? size + 1 : size);
        if (o->data == NULL) {
            Close_02005668(o);
            return FALSE;
        }
        r = FileReader_ReadCompressed(o, o->data, size);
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
        FileReader_Read(o, o->data, size);
        if (term) {
            o->data[size] = 0;
        }
        o->size = alloc;
        Close_02005668(o);
    }
    return TRUE;
}

#pragma thumb reset
