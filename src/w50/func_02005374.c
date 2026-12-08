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

extern Cfg_02005374 data_021145c8;

BOOL func_02018270(void);
void func_0201827c(void);
void func_020382b0(s32, void *);
void *func_02038274(s32, u32);
void func_020cb280(File_02005374 *);
BOOL func_020cb33c(File_02005374 *, Path_02005374);
s32 func_020cb628(File_02005374 *);
void func_020cb45c(File_02005374 *, void *, s32);
void func_020cb3b8(File_02005374 *);

#pragma thumb on

static inline void Release_02005374(Obj_02005374 *o)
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
    o->len = -1;
}

static inline BOOL Open_02005374(File_02005374 *f, Path_02005374 *path)
{
    return (BOOL)(func_020cb33c(f, *path) ? TRUE : FALSE);
}

BOOL func_02005374(Obj_02005374 *o, Path_02005374 *path)
{
    File_02005374 f;

    if (func_02018270()) {
        func_0201827c();
    }
    Release_02005374(o);
    func_020cb280(&f);
    if (!Open_02005374(&f, path)) {
        return FALSE;
    }
    o->len = func_020cb628(&f);
    if (o->len < 0) {
        Release_02005374(o);
        return FALSE;
    }
    if (data_021145c8.f1) {
        o->f10 = o->len + 1;
        o->f18 = 0;
        o->u.buf = func_02038274(2, (o->f10 + 3) & ~3);
        func_020cb45c(&f, o->u.buf, o->len);
        o->u.buf[o->len] = 0;
    } else {
        o->f18 = 0;
        o->u.flag = 1;
        o->f10 = path->a;
        o->f14 = path->b;
    }
    func_020cb3b8(&f);
    return TRUE;
}

#pragma thumb reset
