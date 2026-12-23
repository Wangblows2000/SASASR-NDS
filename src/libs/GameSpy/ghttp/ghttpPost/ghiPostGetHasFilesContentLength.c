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

extern UnkStruct_020a1024 sPostPartLengths;
extern const char data_0210fa94[];
extern const char data_0210fabc[];
extern const char data_0210fac4[];

s32 strlen(const char *s);
s32 ArrayLength(void *a);
void *ArrayNth(void *a, s32 n);
s32 gsXmlWriterGetDataLength(void *b);

s32 ghiPostGetHasFilesContentLength(UnkConn_020a0fd8 *c) {
    s32 count;
    UnkPost_020a0fd8 *post;
    UnkEnt_020a0fd8 *e;
    s32 total;
    s32 i;
    s32 pad;
    s32 n;

    post = c->post;
    total = 0;
    if (sPostPartLengths.bnd == 0) {
        if (post->raw != 0) {
            sPostPartLengths.bnd = 12;
            sPostPartLengths.nameHdr = 12;
            sPostPartLengths.textHdr = 12;
            sPostPartLengths.fileHdr = 12;
            sPostPartLengths.tail = total;
        } else {
            n = strlen(data_0210fa94);
            sPostPartLengths.bnd = n;
            sPostPartLengths.nameHdr = n + 0x2f;
            sPostPartLengths.textHdr = n + 0x4c;
            sPostPartLengths.fileHdr = total;
            sPostPartLengths.tail = n + 4;
        }
    }
    count = ArrayLength(post->list);
    for (i = 0; i < count; i++) {
        e = (UnkEnt_020a0fd8 *)ArrayNth(post->list, i);
        if (e->type == 0) {
            total += sPostPartLengths.nameHdr;
            total += strlen(e->name);
            total += e->len;
        } else if (e->type == 1) {
            s32 raw;
            s32 vlen;
            total += sPostPartLengths.textHdr;
            total += strlen(e->name);
            total += strlen(e->val);
            vlen = ((UnkEnt_020a0fd8 *)ArrayNth(c->lens, i))->len;
            total += vlen;
            raw = post->raw;
            if (raw == 0) {
                total += strlen((char *)e->len);
            }
            if (raw != 0) {
                pad = 4 - strlen(e->name) % 4;
                if (pad != 4) total += pad;
                pad = 4 - strlen(e->val) % 4;
                if (pad != 4) total += pad;
                pad = 4 - vlen % 4;
                if (pad != 4) total += pad;
            }
        } else if (e->type == 2) {
            s32 raw;
            char *name;
            char *file;
            s32 len;
            total += sPostPartLengths.textHdr;
            name = e->name;
            total += strlen(name);
            file = e->file;
            total += strlen(file);
            len = e->len;
            total += len;
            raw = post->raw;
            if (raw == 0) {
                total += strlen(e->val);
            }
            if (raw != 0) {
                pad = 4 - strlen(name) % 4;
                if (pad != 4) total += pad;
                pad = 4 - strlen(file) % 4;
                if (pad != 4) total += pad;
                pad = 4 - len % 4;
                if (pad != 4) total += pad;
            }
        } else if (e->type == 3) {
            total += sPostPartLengths.fileHdr;
            total += gsXmlWriterGetDataLength(e->buf);
            pad = 4 - gsXmlWriterGetDataLength(e->buf) % 4;
            if (pad != 4) total += pad;
            total += strlen(data_0210fabc);
            pad = 4 - strlen(data_0210fabc) % 4;
            if (pad != 4) total += pad;
            total += strlen(data_0210fac4);
            pad = 4 - strlen(data_0210fac4) % 4;
            if (pad != 4) total += pad;
        } else {
            return 0;
        }
    }
    return total + sPostPartLengths.tail;
}

#pragma thumb reset
