// cc: dsi/1.1 (does not match 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020057cc_FileID {
    u32 unk0;
    u32 unk4;
} UnkStruct_020057cc_FileID;

BOOL func_020cb2cc(UnkStruct_020057cc_FileID *id, const char *path);
u32 func_02005668(void *self, UnkStruct_020057cc_FileID *id, u32 a, u32 b);

u32 func_020057cc(void *self, const char *path, u32 a, u32 b) {
    UnkStruct_020057cc_FileID id;
    func_020cb2cc(&id, path);
    return func_02005668(self, &id, a, b);
}

#pragma thumb reset
