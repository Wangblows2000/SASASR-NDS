#include <nitro/types.h>

#pragma thumb on

typedef struct {
    const char *key;
    char *val;
} UnkPair_020b28c4;

typedef struct {
    u8 pad[0x18];
    u32 f18;
} UnkStruct_020b28c4;

UnkPair_020b28c4 *func_0209b238(u32 h, UnkPair_020b28c4 *p);
s32 func_020e378c(const char *s);

char *func_020b28c4(UnkStruct_020b28c4 *c, const char *key, char *def) {
    UnkPair_020b28c4 k;
    UnkPair_020b28c4 *e;
    char *s;
    if (c == 0) {
        return 0;
    }
    k.key = key;
    e = func_0209b238(c->f18, &k);
    if (e == 0 || func_020e378c(s = e->val) == 0) {
        return def;
    }
    return s;
}

#pragma thumb reset
