#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x3c];
    s32 f3c;
} UnkStruct_020751f8;

void func_020d0bb4(void *table, u32 poly);
s32 func_020d0c3c(void *table, const void *data, u32 len);

BOOL func_020751f8(UnkStruct_020751f8 *c) {
    u8 table[0x400];
    s32 crc;
    func_020d0bb4(table, 0xedb88320);
    crc = func_020d0c3c(table, c, 0x3c);
    if (crc == c->f3c) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
