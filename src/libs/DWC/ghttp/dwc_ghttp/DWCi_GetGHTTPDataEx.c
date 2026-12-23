#include <nitro/types.h>

#pragma thumb on

typedef void (*Cb_0208ecb0)(s32 a, s32 b, s32 err, void *arg);
typedef struct { void *arg; Cb_0208ecb0 cb; s32 e; s32 c; } UnkHdr_0208eeb0;
typedef struct UnkStruct_0208eeb0 {
    UnkHdr_0208eeb0 hdr;
    void *buf;
    s32 result;
    struct UnkStruct_0208eeb0 *next;
} UnkStruct_0208eeb0;

BOOL DWCi_IsError(void);
UnkStruct_0208eeb0 *DWCi_AddGHTTPRequest(UnkHdr_0208eeb0 *src);
void DWCi_HandleGHTTPError(s32 err);
void *DWC_Alloc(u32 heap, u32 size);
void DWC_Free(u32 heap, void *p, u32 a);
void DWCi_RemoveGHTTPRequest(UnkStruct_0208eeb0 *node);
s32 ghttpGetExA(s32 a, s32 b, void *buf, s32 len, u32 d, s32 e, s32 f, void *cb1, void *cb2, void *arg);
void DWCi_GHTTPProgressCallback(void);
void DWCi_GHTTPCompletedCallback(void);

s32 DWCi_GetGHTTPDataEx(s32 a, s32 len, s32 c, u32 *d, s32 e, Cb_0208ecb0 cb, void *arg) {
    UnkHdr_0208eeb0 hdr;
    void *buf = 0;
    UnkStruct_0208eeb0 *node;
    s32 r;

    if (DWCi_IsError()) {
        return -8;
    }
    hdr.e = e;
    hdr.arg = arg;
    hdr.cb = cb;
    hdr.c = c;
    node = DWCi_AddGHTTPRequest(&hdr);
    if (node == 0) {
        DWCi_HandleGHTTPError(-5);
        cb(0, 0, -5, arg);
        return -5;
    }
    if (len > 0) {
        buf = DWC_Alloc(4, len);
        if (buf == 0) {
            DWCi_HandleGHTTPError(-5);
            cb(0, 0, -5, arg);
            DWCi_RemoveGHTTPRequest(node);
            return -5;
        }
        node->buf = buf;
    }
    if (d) {
        r = ghttpGetExA(a, 0, buf, len, *d, 0, 0, DWCi_GHTTPProgressCallback, DWCi_GHTTPCompletedCallback, node);
    } else {
        r = ghttpGetExA(a, 0, buf, len, 0, 0, 0, DWCi_GHTTPProgressCallback, DWCi_GHTTPCompletedCallback, node);
    }
    if (r < 0) {
        DWCi_HandleGHTTPError(r);
        cb(0, 0, r, arg);
        if (node->buf) {
            DWC_Free(4, node->buf, 0);
        }
        DWCi_RemoveGHTTPRequest(node);
    }
    node->result = r;
    return r;
}

#pragma thumb reset
