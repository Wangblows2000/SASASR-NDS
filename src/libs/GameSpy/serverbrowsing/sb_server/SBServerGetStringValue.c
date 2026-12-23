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

UnkPair_020b28c4 *TableLookup(u32 h, UnkPair_020b28c4 *p);
s32 strlen(const char *s);

char *SBServerGetStringValue(UnkStruct_020b28c4 *c, const char *key, char *def) {
    UnkPair_020b28c4 k;
    UnkPair_020b28c4 *e;
    char *s;
    if (c == 0) {
        return 0;
    }
    k.key = key;
    e = TableLookup(c->f18, &k);
    if (e == 0 || strlen(s = e->val) == 0) {
        return def;
    }
    return s;
}

#pragma thumb reset
