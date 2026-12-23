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

s32 ArrayLength(void *list);
Kv_020a8700 *ArrayNth(void *list, s32 i);
s32 OS_SPrintf(char *dst, const char *fmt, ...);
u32 strlen(const char *s);
void *gsimalloc(u32 size);
char *strcat(char *d, const char *s);
void B64Encode(const char *in, char *out, s32 len, s32 mode);

static inline u32 B64Len_020a8700(const char *s) {
    return (strlen(s) % 3) ? ((4 - strlen(s) % 3) + (strlen(s) * 4) / 3) : ((strlen(s) * 4) / 3);
}

s32 gpiSaveKeysToBuffer(W97Conn **conn, char **out) {
    char hdr[0x40];
    Info_020a8700 *o = *(Info_020a8700 **)conn;
    s32 total = 0;
    s32 n;
    Kv_020a8700 *kv;
    char *s;
    s32 i;
    char *p;

    n = ArrayLength(o->keys);
    OS_SPrintf(hdr, data_02110c2c, n);
    for (i = 0; i < n; i++) {
        kv = ArrayNth(o->keys, i);
        { u32 kl = B64Len_020a8700(kv->key); total += kl + 2 + B64Len_020a8700(kv->val); }
    }
    *out = gsimalloc(strlen(hdr) + total + 1);
    if (*out == NULL) {
        gsDebugFormat(1, 2, 1, data_02110c38);
        gpiSetErrorString(conn, data_02110bf4);
        return 1;
    }
    p = *out + OS_SPrintf(*out, hdr);
    for (i = 0; i < n; i++) {
        kv = ArrayNth(o->keys, i);
        strcat(p, data_02110c64);
        p++;
        s = kv->key;
        B64Encode(s, p, strlen(s), 2);
        p += B64Len_020a8700(kv->key);
        strcat(p, data_02110c64);
        p++;
        s = kv->val;
        B64Encode(s, p, strlen(s), 2);
        p += B64Len_020a8700(kv->val);
    }
    return 0;
}

#pragma thumb reset
