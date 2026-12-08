#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 f0[0x48];
} UnkFile_w29;

typedef struct {
    u8 f0[0x2c];
    u8 f2c[0x1b144 - 0x2c];
    void *f1b144;
} UnkMb_w29;

extern UnkMb_w29 *data_0212037c;
void func_020cb280(UnkFile_w29 *f);
BOOL func_020cb61c(UnkFile_w29 *f, u32 id);
BOOL func_020d2020(UnkFile_w29 *f);
BOOL func_020d2078(UnkFile_w29 *f, void *buf, u32 size);
BOOL func_020d247c(u32 *p, void *buf);
void func_020cb3b8(UnkFile_w29 *f);

BOOL func_0208a648(u32 *p) {
    UnkFile_w29 file;
    UnkFile_w29 *fp;
    BOOL ret = FALSE;
    if (*p == 0) {
        fp = NULL;
    } else {
        fp = &file;
        func_020cb280(fp);
        if (!func_020cb61c(fp, *p)) {
            return FALSE;
        }
    }
    if (func_020d2020(fp)) {
        data_0212037c->f1b144 = data_0212037c->f2c;
        if (data_0212037c->f1b144 != NULL && func_020d2078(fp, data_0212037c->f1b144, 0x10000) &&
            func_020d247c(p, data_0212037c->f1b144)) {
            ret = TRUE;
        }
    }
    if (fp == &file) {
        func_020cb3b8(&file);
    }
    return ret;
}

#pragma thumb reset
