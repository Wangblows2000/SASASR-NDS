#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 idx[0x18];
} UnkPerm_02070a4c;

typedef struct {
    s8 *keyB;  /* 0x00 */
    u32 unk4;
    s8 *keyA;  /* 0x08 */
} UnkKeys_02070a4c;

extern UnkPerm_02070a4c data_020fab94;
extern UnkKeys_02070a4c data_0210c034;
void func_02070c38(const void *src, u8 *out, u32 a, u32 b);

void func_02070a4c(const void *src, u8 *out) {
    UnkPerm_02070a4c perm = data_020fab94;
    s32 i;
    s32 j;
    u8 b;
    u8 a;
    u8 v;
    u8 *pp;
    u8 tmp;
    u8 nb;
    func_02070c38(src, out, 0x20, 0x18);
    for (i = 0; i < 0x18; i++) {
        out[i] ^= data_0210c034.keyA[i];
    }
    for (j = 0; j < 0x18; j++) {
        b = j;
        a = b;
        v = out[j];
        while (perm.idx[a] != 0xff) {
            pp = &perm.idx[a];
            a = *pp;
            tmp = out[a];
            nb = perm.idx[b];
            *pp = 0xff;
            out[nb] = v;
            b = a;
            v = tmp;
        }
    }
    for (i = 0; i < 0x18; i++) {
        out[i] ^= data_0210c034.keyB[i];
    }
}

#pragma thumb reset
