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

BOOL func_02075744(void);
UnkStruct_0208eeb0 *func_0208eeb0(UnkHdr_0208eeb0 *src);
void func_0208ede8(s32 err);
void *func_020758c0(u32 heap, u32 size);
void func_020758ec(u32 heap, void *p, u32 a);
void func_0208eef0(UnkStruct_0208eeb0 *node);
s32 func_020a0dc8(s32 a, s32 b, void *buf, s32 len, u32 d, s32 e, s32 f, void *cb1, void *cb2, void *arg);
void func_0208ec8c(void);
void func_0208ec38(void);

s32 func_0208ecb0(s32 a, s32 len, s32 c, u32 *d, s32 e, Cb_0208ecb0 cb, void *arg) {
    UnkHdr_0208eeb0 hdr;
    void *buf = 0;
    UnkStruct_0208eeb0 *node;
    s32 r;

    if (func_02075744()) {
        return -8;
    }
    hdr.e = e;
    hdr.arg = arg;
    hdr.cb = cb;
    hdr.c = c;
    node = func_0208eeb0(&hdr);
    if (node == 0) {
        func_0208ede8(-5);
        cb(0, 0, -5, arg);
        return -5;
    }
    if (len > 0) {
        buf = func_020758c0(4, len);
        if (buf == 0) {
            func_0208ede8(-5);
            cb(0, 0, -5, arg);
            func_0208eef0(node);
            return -5;
        }
        node->buf = buf;
    }
    if (d) {
        r = func_020a0dc8(a, 0, buf, len, *d, 0, 0, func_0208ec8c, func_0208ec38, node);
    } else {
        r = func_020a0dc8(a, 0, buf, len, 0, 0, 0, func_0208ec8c, func_0208ec38, node);
    }
    if (r < 0) {
        func_0208ede8(r);
        cb(0, 0, r, arg);
        if (node->buf) {
            func_020758ec(4, node->buf, 0);
        }
        func_0208eef0(node);
    }
    node->result = r;
    return r;
}

#pragma thumb reset
