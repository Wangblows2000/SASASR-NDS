// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020052e4_File {
    u8 unk0[0x48];
} UnkStruct_020052e4_File;

void func_020cb280(UnkStruct_020052e4_File *f);
BOOL func_020cb61c(UnkStruct_020052e4_File *f, const char *path);
BOOL func_020cb3b8(UnkStruct_020052e4_File *f);

static inline BOOL OpenFile(UnkStruct_020052e4_File *f, const char *path) {
    return func_020cb61c(f, path) ? TRUE : FALSE;
}

BOOL func_020052e4(const char *path) {
    UnkStruct_020052e4_File f;

    func_020cb280(&f);
    if (!OpenFile(&f, path)) {
        return FALSE;
    }
    func_020cb3b8(&f);
    return TRUE;
}

#pragma thumb reset
