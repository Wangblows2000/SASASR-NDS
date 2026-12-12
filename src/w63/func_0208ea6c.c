#include <nitro/types.h>
#include "w63/hctx.h"

#pragma thumb on

typedef struct {
    char *path;
    s32 len;
} UnkArg_0208ea6c;

extern char data_0210eb08[];
extern char data_0210ea84[];
extern char data_0210eb10[];
extern char data_0210eb14[];
extern char *data_0210e9e0;
extern char data_0210e9f4[];
extern char data_0210eb38[];
extern char data_0210eb64[];
extern char data_0210eb1c[];
extern char data_0210ea58[];

void *func_020758c0(u32 heap, u32 size);
void func_020758ec(u32 heap, void *p, u32 a);
s32 func_0208e42c(s32 n);
u32 func_020e378c(const char *s);
s32 func_020d683c(char *dst, u32 n, const char *fmt, ...);
s32 func_020d680c(char *dst, const char *fmt, ...);
void func_020e1294(void *dst, const void *src, u32 n);
s32 func_0208e790(char *out, u8 *a, s32 alen, u8 *b, u32 blen);

s32 func_0208ea6c(char *host, char *path, u8 *data, s32 len, BOOL (*cb)(void *, s32), BOOL flag) {
    char num[16];
    UnkArg_0208ea6c arg;
    s32 n0;
    u32 l1;
    u32 l2;
    s32 l3;
    u32 l4;
    u32 l5;
    u32 l6;
    char *p;

    if (data_0210e9e4.unkc != 1) {
        return 3;
    }
    if (data_0210e9e4.unk54) {
        func_020758ec(8, data_0210e9e4.unk54, 0);
        data_0210e9e4.unk54 = 0;
    }
    n0 = func_0208e42c(len + 12);
    l1 = func_020e378c(data_0210eb08);
    l2 = func_020e378c(data_0210ea84);
    l3 = func_020d683c(num, 0x10, data_0210eb10, path);
    l4 = func_020e378c(data_0210eb14);
    l5 = func_020e378c(host);
    l6 = func_020e378c(data_0210e9e0);
    data_0210e9e4.unk54 = func_020758c0(8, n0 + (l1 + ((l2 + (l3 + (l4 + (l5 + (l6 + func_020e378c(data_0210e9f4)))))) + 0x29)));
    if (data_0210e9e4.unk54 == 0) {
        return 2;
    }
    func_020d680c(data_0210e9e4.unk54, data_0210eb1c, data_0210e9e0, data_0210e9f4, host, path, data_0210eb38, data_0210eb64);
    p = data_0210e9e4.unk54;
    data_0210e9e4.unk5c = p + func_020e378c(p);
    data_0210e9e4.unk58 = data_0210e9e4.unk5c - func_020e378c(data_0210eb08) - 0x28;
    arg.path = path;
    arg.len = len;
    if (func_0208e790(data_0210e9e4.unk5c, (u8 *)&arg, 8, data, len) == 2) {
        func_020758ec(8, data_0210e9e4.unk54, 0);
        data_0210e9e4.unk54 = 0;
        return 2;
    }
    if (flag) {
        func_020e1294(data_0210e9e4.unk58, data_0210ea58, 0x28);
        data_0210e9e4.state = 6;
    } else {
        *(data_0210e9e4.unk58 - func_020e378c(data_0210ea84)) = 0;
        data_0210e9e4.state = 4;
    }
    data_0210e9e4.unk70 = cb;
    return 0;
}

#pragma thumb reset
