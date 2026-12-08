#include <nitro/types.h>
#include <w41/ssl.h>

#pragma thumb on

void func_020bf01c(void *ctx);
void func_020bf04c(void *ctx, const void *p, u32 n);
void func_020bf0cc(void *ctx, u8 *out);
void func_020bf6c8(void *ctx);
void func_020bf700(void *ctx, const void *p, u32 n);
void func_020bf780(void *ctx, u8 *out);
void *func_020bcaf8(W41Ssl *s, const char *name);
u32 func_020bcf6c(W41Ssl *s, void *e);

u32 func_020bd090(W41Ssl *s) {
    u32 flag;
    void *e;
    u8 *h;
    if (s->noverify != 0) {
        flag = 0;
    } else {
        flag = 0x8000;
    }
    if (s->certidx == -1) return flag | 4;
    switch (s->certtype) {
    case 3:
        h = s->md5;
        func_020bf01c(h);
        func_020bf04c(h, s->certstart, s->certend - s->certstart);
        func_020bf0cc(h, s->digest);
        s->digestlen = 0x10;
        break;
    case 4:
        h = s->sha;
        func_020bf6c8(h);
        func_020bf700(h, s->certstart, s->certend - s->certstart);
        func_020bf780(h, s->digest);
        s->digestlen = 0x14;
        break;
    default:
        return flag | 3;
    }
    e = func_020bcaf8(s, s->name);
    if (e == 0) return flag | 1;
    return func_020bcf6c(s, e) | flag;
}

#pragma thumb reset
