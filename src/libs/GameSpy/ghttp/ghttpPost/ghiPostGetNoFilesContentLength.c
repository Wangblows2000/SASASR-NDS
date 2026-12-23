#include <nitro/types.h>
#include "w33/darr.h"

#pragma thumb on

typedef struct {
    s32 type;           /* 0x00 */
    char *name;         /* 0x04 */
    void *data;         /* 0x08 */
    s32 len;            /* 0x0c */
    u8 pad10[4];
    s32 extra;          /* 0x14 */
} UnkPart_020a0f78;

typedef struct {
    W33Arr *parts;
} UnkPost_020a0f78;

typedef struct {
    u8 pad0[0x160];
    UnkPost_020a0f78 *post;     /* 0x160 */
} UnkReq_020a0f78;

u32 strlen(const char *s);
s32 gsXmlWriterGetDataLength(void *p);

s32 ghiPostGetNoFilesContentLength(UnkReq_020a0f78 *r) {
    UnkPost_020a0f78 *post = r->post;
    s32 total = 0;
    s32 n;
    s32 i;
    UnkPart_020a0f78 *e;
    n = ArrayLength(post->parts);
    if (n == 0) {
        return total;
    }
    for (i = 0; i < n; i++) {
        e = (UnkPart_020a0f78 *)ArrayNth(post->parts, i);
        if (e->type == 0) {
            total += strlen(e->name); total += e->len; total += e->extra * 2; total += 1;
        } else if (e->type == 3) {
            total += gsXmlWriterGetDataLength(e->data);
        }
    }
    return total + (n - 1);
}

#pragma thumb reset
