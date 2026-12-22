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

extern Cfg_02005668 data_021145c8;

void func_02038350(void *);
void *func_02038338(s32);
void func_020382b0(s32, void *);
BOOL func_02005374(Obj_02005668 *, Path_02005668 *);
s32 func_0200551c(Obj_02005668 *, void *, s32);
void func_02005468(Obj_02005668 *, void *, s32);
void func_020d5208(const void *, void *, u32);
void func_020cb280(File_02005668 *);
BOOL func_020cb33c(File_02005668 *, Path_02005668);
s32 func_020cb45c(File_02005668 *, void *, s32);

#pragma thumb on

static inline void FreeData_02005668(Obj_02005668 *o)
{
    if (o->data != NULL) {
        func_02038350(o->data);
    }
    o->data = NULL;
    o->size = 0;
}

static inline void Close_02005668(Obj_02005668 *o)
{
    if (data_021145c8.f1) {
        if (o->u.buf != NULL) {
            func_020382b0(2, o->u.buf);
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

    if (data_021145c8.f1) {
        func_020d5208(o->u.buf, &hdr, 4);
    } else {
        func_020cb280(&f);
        func_020cb33c(&f, o->path);
        func_020cb45c(&f, &hdr, 4);
        return hdr >> 8;
    }
    return hdr >> 8;
}

BOOL func_02005668(Obj_02005668 *o, Path_02005668 *path, BOOL term, BOOL comp)
{
    s32 size;
    s32 alloc;
    s32 r;

    FreeData_02005668(o);
    if (!func_02005374(o, path)) {
        return FALSE;
    }
    if (comp) {
        size = ReadSize_02005668(o);
        o->data = func_02038338(term ? size + 1 : size);
        if (o->data == NULL) {
            Close_02005668(o);
            return FALSE;
        }
        r = func_0200551c(o, o->data, size);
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
        o->data = func_02038338(alloc);
        func_02005468(o, o->data, size);
        if (term) {
            o->data[size] = 0;
        }
        o->size = alloc;
        Close_02005668(o);
    }
    return TRUE;
}

#pragma thumb reset
