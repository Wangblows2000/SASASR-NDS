#include <nitro/types.h>
#include <w41/ssl.h>

#pragma thumb on

void CPSi_md5_init(void *ctx);
void CPSi_md5_calc(void *ctx, const void *p, u32 n);
void CPSi_md5_result(void *ctx, u8 *out);
void CPSi_sha1_init(void *ctx);
void CPSi_sha1_calc(void *ctx, const void *p, u32 n);
void CPSi_sha1_result(void *ctx, u8 *out);
void *get_rootCA(W41Ssl *s, const char *name);
u32 validate_signature(W41Ssl *s, void *e);

u32 auth_cert(W41Ssl *s) {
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
        CPSi_md5_init(h);
        CPSi_md5_calc(h, s->certstart, s->certend - s->certstart);
        CPSi_md5_result(h, s->digest);
        s->digestlen = 0x10;
        break;
    case 4:
        h = s->sha;
        CPSi_sha1_init(h);
        CPSi_sha1_calc(h, s->certstart, s->certend - s->certstart);
        CPSi_sha1_result(h, s->digest);
        s->digestlen = 0x14;
        break;
    default:
        return flag | 3;
    }
    e = get_rootCA(s, s->name);
    if (e == 0) return flag | 1;
    return validate_signature(s, e) | flag;
}

#pragma thumb reset
