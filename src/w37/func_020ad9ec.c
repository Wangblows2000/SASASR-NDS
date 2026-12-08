#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[0x20]; } UnkStruct_020ad9ec_k;
typedef struct {
    u8 pad0[0xc];
    s32 state;
    u8 pad10[0x38 - 0x10];
    void *buf;    /* 0x38 */
    s32 bufLen;   /* 0x3c */
    u8 pad40[0x68 - 0x40];
    UnkStruct_020ad9ec_k key;
} UnkStruct_020ad9ec;

BOOL func_020ad804(UnkStruct_020ad9ec *);
BOOL func_020accd0(const u8 *, UnkStruct_020ad9ec_k *);
void func_020acc30(UnkStruct_020ad9ec_k *, const void *);
BOOL func_020ae744(UnkStruct_020ad9ec *, UnkStruct_020ad9ec_k *, void *, s32);
void func_0209c69c(void *);

BOOL func_020ad9ec(UnkStruct_020ad9ec *o, const u8 *data, s32 len) {
    UnkStruct_020ad9ec_k k;
    if (o->state != 0) return func_020ad804(o) ? TRUE : FALSE;
    if (len < 0x40) return func_020ad804(o) ? TRUE : FALSE;
    if (!func_020accd0(data, &o->key)) return func_020ad804(o) ? TRUE : FALSE;
    func_020acc30(&k, data + 0x20);
    if (!func_020ae744(o, &k, o->buf, o->bufLen)) return FALSE;
    if (o->buf != NULL) {
        func_0209c69c(o->buf);
        o->buf = NULL;
    }
    o->state = 1;
    return TRUE;
}

#pragma thumb reset
