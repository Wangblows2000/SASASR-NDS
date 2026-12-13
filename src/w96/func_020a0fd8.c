#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020a1024 {
    s32 fileHdr;        /* 0x00 */
    s32 tail;           /* 0x04 */
    s32 textHdr;        /* 0x08 */
    s32 nameHdr;        /* 0x0c */
    s32 bnd;            /* 0x10 */
} UnkStruct_020a1024;

typedef struct UnkEnt_020a0fd8 {
    s32 type;           /* 0x00 */
    char *name;         /* 0x04 */
    void *buf;          /* 0x08 */
    s32 len;            /* 0x0c */
    char *val;          /* 0x10 */
    char *file;         /* 0x14 */
} UnkEnt_020a0fd8;

typedef struct UnkPost_020a0fd8 {
    void *list;         /* 0x00 */
    u8 pad4[0x14 - 4];
    s32 raw;            /* 0x14 */
} UnkPost_020a0fd8;

typedef struct UnkConn_020a0fd8 {
    u8 pad0[0x160];
    UnkPost_020a0fd8 *post; /* 0x160 */
    void *lens;         /* 0x164 */
} UnkConn_020a0fd8;

extern UnkStruct_020a1024 data_02121024;
extern const char data_0210fa94[];
extern const char data_0210fabc[];
extern const char data_0210fac4[];

s32 func_020e378c(const char *s);
s32 func_0209ae5c(void *a);
void *func_0209ae60(void *a, s32 n);
s32 func_0209eaa4(void *b);

s32 func_020a0fd8(UnkConn_020a0fd8 *c) {
    s32 count;
    UnkPost_020a0fd8 *post;
    UnkEnt_020a0fd8 *e;
    s32 total;
    s32 i;
    s32 pad;
    s32 n;

    post = c->post;
    total = 0;
    if (data_02121024.bnd == 0) {
        if (post->raw != 0) {
            data_02121024.bnd = 12;
            data_02121024.nameHdr = 12;
            data_02121024.textHdr = 12;
            data_02121024.fileHdr = 12;
            data_02121024.tail = total;
        } else {
            n = func_020e378c(data_0210fa94);
            data_02121024.bnd = n;
            data_02121024.nameHdr = n + 0x2f;
            data_02121024.textHdr = n + 0x4c;
            data_02121024.fileHdr = total;
            data_02121024.tail = n + 4;
        }
    }
    count = func_0209ae5c(post->list);
    for (i = 0; i < count; i++) {
        e = (UnkEnt_020a0fd8 *)func_0209ae60(post->list, i);
        if (e->type == 0) {
            total += data_02121024.nameHdr;
            total += func_020e378c(e->name);
            total += e->len;
        } else if (e->type == 1) {
            s32 raw;
            s32 vlen;
            total += data_02121024.textHdr;
            total += func_020e378c(e->name);
            total += func_020e378c(e->val);
            vlen = ((UnkEnt_020a0fd8 *)func_0209ae60(c->lens, i))->len;
            total += vlen;
            raw = post->raw;
            if (raw == 0) {
                total += func_020e378c((char *)e->len);
            }
            if (raw != 0) {
                pad = 4 - func_020e378c(e->name) % 4;
                if (pad != 4) total += pad;
                pad = 4 - func_020e378c(e->val) % 4;
                if (pad != 4) total += pad;
                pad = 4 - vlen % 4;
                if (pad != 4) total += pad;
            }
        } else if (e->type == 2) {
            s32 raw;
            char *name;
            char *file;
            s32 len;
            total += data_02121024.textHdr;
            name = e->name;
            total += func_020e378c(name);
            file = e->file;
            total += func_020e378c(file);
            len = e->len;
            total += len;
            raw = post->raw;
            if (raw == 0) {
                total += func_020e378c(e->val);
            }
            if (raw != 0) {
                pad = 4 - func_020e378c(name) % 4;
                if (pad != 4) total += pad;
                pad = 4 - func_020e378c(file) % 4;
                if (pad != 4) total += pad;
                pad = 4 - len % 4;
                if (pad != 4) total += pad;
            }
        } else if (e->type == 3) {
            total += data_02121024.fileHdr;
            total += func_0209eaa4(e->buf);
            pad = 4 - func_0209eaa4(e->buf) % 4;
            if (pad != 4) total += pad;
            total += func_020e378c(data_0210fabc);
            pad = 4 - func_020e378c(data_0210fabc) % 4;
            if (pad != 4) total += pad;
            total += func_020e378c(data_0210fac4);
            pad = 4 - func_020e378c(data_0210fac4) % 4;
            if (pad != 4) total += pad;
        } else {
            return 0;
        }
    }
    return total + data_02121024.tail;
}

#pragma thumb reset
