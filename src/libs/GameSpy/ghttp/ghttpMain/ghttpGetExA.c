#include <nitro/types.h>
#include "w34/gbuf.h"

#pragma thumb on

extern s32 ghiReferenceCount;

typedef struct UnkStruct_020a0dc8 {
    u8 pad0[4];
    s32 id;             /* 0x004 */
    u8 pad8[4];
    s32 unkC;           /* 0x00c */
    u8 pad10[4];
    char *url;          /* 0x014 */
    u8 pad18[0x2c - 0x18];
    char *headers;      /* 0x02c */
    u8 pad30[4];
    s32 unk34;          /* 0x034 */
    u8 pad38[0x40 - 0x38];
    void *unk40;        /* 0x040 */
    void *unk44;        /* 0x044 */
    void *unk48;        /* 0x048 */
    u8 pad4C[0xe4 - 0x4c];
    W34GBuf post;       /* 0x0e4 */
    s32 hasPost;        /* 0x108 */
    u8 pad10C[0x158 - 0x10c];
    void *unk158;       /* 0x158 */
    u8 pad15C[4];
    void *unk160;       /* 0x160 */
} UnkStruct_020a0dc8;

void ghttpStartup(void);
UnkStruct_020a0dc8 *ghiNewConnection(void);
char *goastrdup(const char *s);
BOOL ghiFreeConnection(UnkStruct_020a0dc8 *c);
BOOL ghiInitFixedBuffer(UnkStruct_020a0dc8 *c, W34GBuf *b, const void *data, s32 len);
BOOL ghiInitBuffer(UnkStruct_020a0dc8 *c, W34GBuf *b, s32 size, s32 grow);
BOOL ghiPostInitState(UnkStruct_020a0dc8 *c);
BOOL ghiProcessConnection(UnkStruct_020a0dc8 *c);
void msleep(s32 ms);

s32 ghttpGetExA(const char *url, const char *headers, const void *post, s32 postLen, void *a4, void *a5,
                  s32 blocking, void *a7, void *a8, void *a9) {
    UnkStruct_020a0dc8 *c;
    BOOL ok;
    if (url == NULL || url[0] == 0) {
        return -1;
    }
    if (postLen < 0) {
        return -1;
    }
    if (post != NULL && postLen == 0) {
        return -1;
    }
    if (ghiReferenceCount == 0) {
        ghttpStartup();
    }
    c = ghiNewConnection();
    if (c == NULL) {
        return -1;
    }
    c->unkC = 0;
    c->url = goastrdup(url);
    if (c->url == NULL) {
        ghiFreeConnection(c);
        return -1;
    }
    if (headers != NULL && headers[0] != 0) {
        c->headers = goastrdup(headers);
        if (c->headers == NULL) {
            ghiFreeConnection(c);
            return -1;
        }
    }
    c->unk160 = a4;
    c->unk34 = blocking;
    c->unk40 = a7;
    c->unk44 = a8;
    c->unk48 = a9;
    c->unk158 = a5;
    c->hasPost = post != NULL ? TRUE : FALSE;
    if (c->hasPost) {
        ok = ghiInitFixedBuffer(c, &c->post, post, postLen);
    } else {
        ok = ghiInitBuffer(c, &c->post, 0x800, 0x800);
    }
    if (!ok) {
        ghiFreeConnection(c);
        return -1;
    }
    if (a4 != NULL && !ghiPostInitState(c)) {
        ghiFreeConnection(c);
        return -1;
    }
    if (blocking) {
        while (!ghiProcessConnection(c)) {
            msleep(10);
        }
        return 0;
    }
    return c->id;
}

#pragma thumb reset
