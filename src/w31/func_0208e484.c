#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xc];
    u32 unkC;
    u8 pad10[0x34];
    u32 unk44;
    u32 unk48;
    u32 unk4C;
    u32 unk50;
} UnkStruct_0210e9e4;
typedef struct { u8 b[0x14]; } UnkKey_0210ea14;
extern UnkStruct_0210e9e4 data_0210e9e4;
extern char data_0210e9f4[];
extern char data_0210ea14[];
u32 func_020e378c(const char *);
void func_020e3818(char *, const char *, u32);

BOOL func_0208e484(const char *name, const char *key, u32 a2, u32 a3, u32 mask, u32 a5) {
    s32 cnt = 0;
    s32 i;
    data_0210e9e4.unkC = 0;
    if (func_020e378c(name) >= 0x20) {
        return cnt;
    }
    if (func_020e378c(key) != 0x14) {
        return cnt;
    }
    if ((a2 - 5) & 7) {
        return cnt;
    }
    if (!(a3 & 1)) {
        return cnt;
    }
    for (i = 0; i < 32; i++) {
        if (((mask >> i) & 1) == 1) {
            cnt++;
        }
    }
    if (cnt != 1) {
        return FALSE;
    }
    func_020e3818(data_0210e9f4, name, 0x20);
    *(UnkKey_0210ea14 *)data_0210ea14 = *(const UnkKey_0210ea14 *)key;
    data_0210e9e4.unk44 = a2;
    data_0210e9e4.unk48 = a3;
    data_0210e9e4.unk4C = mask;
    data_0210e9e4.unk50 = a5;
    data_0210e9e4.unkC = 1;
    return TRUE;
}

#pragma thumb reset
