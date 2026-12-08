#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x48];
} FSFile_w48;

void func_020cb280(FSFile_w48 *f);
BOOL func_020cb36c(FSFile_w48 *f, const void *name, u32 mode);
u32 func_020cb3dc(FSFile_w48 *f);
BOOL func_020cb3b8(FSFile_w48 *f);
s32 func_020cb45c(FSFile_w48 *f, void *buf, s32 len);

BOOL func_020d2ab4(const void *name, u8 *dst, BOOL big) {
    FSFile_w48 file;
    u32 size = big ? 0x200 : 0x20;
    BOOL ret;
    if (big) {
        dst += 0x20;
    }
    if (name == NULL) {
        return FALSE;
    }
    func_020cb280(&file);
    ret = TRUE;
    if (!func_020cb36c(&file, name, 1)) {
        return FALSE;
    }
    if (size != func_020cb3dc(&file)) {
        func_020cb3b8(&file);
        return FALSE;
    }
    func_020cb45c(&file, dst, size);
    func_020cb3b8(&file);
    return ret;
}

#pragma thumb reset
