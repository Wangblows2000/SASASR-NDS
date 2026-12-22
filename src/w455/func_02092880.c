#include <nitro/types.h>

typedef struct {
    u32 unk0;
    void *obj;
    u32 unk8;
    char *str;          /* 0x0c */
} UnkStruct93_021205fc;

extern UnkStruct93_021205fc data_021205fc;
extern char data_0210ebe4[];

void func_020758ec(u32 heap, void *p, u32 c);
s32 func_02094b90(char *buf, s32 a, u32 b, u32 c, u32 d);
u32 func_020e378c(const char *s);
void *func_020758c0(u32 heap, u32 size);
void func_02093f80(s32 err, s32 code);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020947f8(u32 a, u32 b, u32 c, u32 d);
u8 *func_020996c0(void);
#define F32(o) (*(u32 *)(func_020996c0() + (o)))
void func_02098f00(u32 a, u32 b, u32 c);
void func_020996cc(s32 v);
u32 func_020b300c(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, void (*cb)(void), u32 h);
void func_02097f80(void);
BOOL func_02097da8(u32 v);
void func_02094480(s32 v);
BOOL func_02092758(u32 v);
void func_020b0b84(u32 p);
u32 func_0209492c(u32 v);

#pragma thumb on
void func_02092880(u32 a0, u32 a1, const char *str, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11)
{
    char buf[0x100];
    s32 n;

    if (data_021205fc.str != 0) {
        func_020758ec(4, data_021205fc.str, 0);
        data_021205fc.str = 0;
    }
    if (str != 0) {
        n = func_02094b90(buf, -1, 0x20, 3, 3);
        n = sizeof(buf) - n - func_020e378c(data_0210ebe4);
        data_021205fc.str = func_020758c0(4, n);
        if (data_021205fc.str == 0) {
            func_02093f80(9, -0x13881);
            return;
        }
        func_020d5208(str, data_021205fc.str, n);
        data_021205fc.str[n - 1] = 0;
    }
    func_020947f8(0, a1, a3, a4);
    F32(0x778) = a5;
    F32(0x77c) = a6;
    F32(0x780) = a7;
    F32(0x784) = a8;
    F32(0x7b0) = a0;
    func_02098f00(a9, a10, a11);
    func_020996cc(0x16);
    if (F32(0x5e0) == 0) {
        F32(0x5e0) = func_020b300c(F32(0x684), F32(0x684), F32(0x688), 0, 0x14, 1, 0, func_02097f80, 0);
    }
    if (F32(0x5e0) == 0 && func_02097da8(5) != 0) {
        return;
    }
    func_02094480(3);
    if (F32(0x10) == 0) {
        if (func_02092758(F32(0x678)) != 0) {
            return;
        }
    } else {
        func_020b0b84(F32(0x10));
    }
    if (func_02097da8(func_0209492c(F32(0x678))) != 0) {
        return;
    }
}
#pragma thumb reset
