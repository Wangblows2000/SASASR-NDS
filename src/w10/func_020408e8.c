#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x48];
} UnkFile_020408e8;

typedef struct {
    u32 f0;
} UnkArg_020408e8;

typedef struct {
    u8 pad0[0x30];
    void *f30;
} UnkStruct_020408e8;

void func_020cb280(UnkFile_020408e8 *);
BOOL func_020cb61c(UnkFile_020408e8 *, u32);
BOOL func_020d2020(UnkFile_020408e8 *);
void func_02037fe0(int);
void *func_0203803c(int, u32);
void func_02037ff8(void);
BOOL func_020d2078(UnkFile_020408e8 *, void *, u32);
BOOL func_020d247c(UnkArg_020408e8 *, void *);
void func_020380d0(int, void *);
void func_020cb3b8(UnkFile_020408e8 *);

BOOL func_020408e8(UnkStruct_020408e8 *p, UnkArg_020408e8 *a) {
    UnkFile_020408e8 file;
    UnkFile_020408e8 *fp;
    BOOL ok = FALSE;
    if (a->f0 == 0) {
        fp = NULL;
    } else {
        fp = &file;
        func_020cb280(fp);
        if (!func_020cb61c(fp, a->f0)) {
            return ok;
        }
    }
    if (func_020d2020(fp)) {
        u32 size;
        func_02037fe0(2);
        size = 0x10000;
        p->f30 = func_0203803c(3, size);
        func_02037ff8();
        if (p->f30 != NULL) {
            if (func_020d2078(fp, p->f30, size) && func_020d247c(a, p->f30)) {
                ok = TRUE;
            }
            if (!ok && p->f30 != NULL) {
                func_020380d0(3, p->f30);
                p->f30 = NULL;
            }
        }
    }
    if (fp == &file) {
        func_020cb3b8(&file);
    }
    return ok;
}

#pragma thumb reset
