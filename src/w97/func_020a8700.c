#include <nitro/types.h>
#include "w97/gpi.h"

#pragma thumb on

typedef struct {
    char *key;
    char *val;
} Kv_020a8700;

typedef struct {
    u8 pad0[0x3b4];
    void *keys;         /* 0x3b4 */
} Info_020a8700;

extern char data_02110c2c[];
extern char data_02110c38[];
extern char data_02110bf4[];
extern char data_02110c64[];

s32 func_0209ae5c(void *list);
Kv_020a8700 *func_0209ae60(void *list, s32 i);
s32 func_020d680c(char *dst, const char *fmt, ...);
u32 func_020e378c(const char *s);
void *func_0209c67c(u32 size);
char *func_020e384c(char *d, const char *s);
void func_0209c44c(const char *in, char *out, s32 len, s32 mode);

static inline u32 B64Len_020a8700(const char *s) {
    return (func_020e378c(s) % 3) ? ((4 - func_020e378c(s) % 3) + (func_020e378c(s) * 4) / 3) : ((func_020e378c(s) * 4) / 3);
}

s32 func_020a8700(W97Conn **conn, char **out) {
    char hdr[0x40];
    Info_020a8700 *o = *(Info_020a8700 **)conn;
    s32 total = 0;
    s32 n;
    Kv_020a8700 *kv;
    char *s;
    s32 i;
    char *p;

    n = func_0209ae5c(o->keys);
    func_020d680c(hdr, data_02110c2c, n);
    for (i = 0; i < n; i++) {
        kv = func_0209ae60(o->keys, i);
        { u32 kl = B64Len_020a8700(kv->key); total += kl + 2 + B64Len_020a8700(kv->val); }
    }
    *out = func_0209c67c(func_020e378c(hdr) + total + 1);
    if (*out == NULL) {
        func_0209c578(1, 2, 1, data_02110c38);
        func_020abe88(conn, data_02110bf4);
        return 1;
    }
    p = *out + func_020d680c(*out, hdr);
    for (i = 0; i < n; i++) {
        kv = func_0209ae60(o->keys, i);
        func_020e384c(p, data_02110c64);
        p++;
        s = kv->key;
        func_0209c44c(s, p, func_020e378c(s), 2);
        p += B64Len_020a8700(kv->key);
        func_020e384c(p, data_02110c64);
        p++;
        s = kv->val;
        func_0209c44c(s, p, func_020e378c(s), 2);
        p += B64Len_020a8700(kv->val);
    }
    return 0;
}

#pragma thumb reset
