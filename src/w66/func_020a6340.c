#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padc[0x18 - 0xc];
    s32 f18;
    s32 f1c;
} Node_020a6340;

extern char data_02110688[];
extern char data_0211069c[];

int func_020a3a3c(u8 **p);
void func_020abe88(void *p, const char *msg);
void func_020abc04(char *dst, const char *src, u32 n);
void func_0209c164(char *s);
void *func_0209c67c(u32 size);
void func_020e12e0(void *dst, s32 c, u32 n);
int func_020a8b54(u8 **p, s32 a, void *req, Node_020a6340 **out, s32 b, s32 c, s32 d);
int func_020a60c4(u8 **p, Node_020a6340 *n);
void func_020a8938(u8 **p, Node_020a6340 *n);
void func_020a6fd0(u8 **p, s32 a);
int func_020a3f4c(u8 **p, BOOL block);

int func_020a6340(u8 **p, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5,
                  const char *s6, const char *s7, s32 a8, s32 a9, s32 a10, s32 a11, s32 a12) {
    u8 *o;
    u8 *req;
    Node_020a6340 *node;
    int r;
    o = *p;
    if (*(s32 *)(o + 0x1f4) == 4) {
        r = func_020a3a3c(p);
        if (r != 0)
            return r;
    }
    if (*(s32 *)(o + 0x1f4) != 0) {
        func_020abe88(p, data_02110688);
        return 2;
    }
    *(s32 *)(o + 0x10c) = 1;
    func_020abc04((char *)(o + 0x110), s1, 0x1f);
    func_020abc04((char *)(o + 0x12f), s2, 0x15);
    func_020abc04((char *)(o + 0x144), s3, 0x33);
    func_020abc04((char *)(o + 0x177), s4, 0x1f);
    func_0209c164((char *)(o + 0x144));
    req = func_0209c67c(0x308);
    if (req == 0) {
        func_020abe88(p, data_0211069c);
        return 1;
    }
    func_020e12e0(req, 0, 0x308);
    *(s32 *)(req + 0x304) = a9;
    if (s5[0] != 0 && s6[0] != 0) {
        func_020abc04((char *)(req + 0xc2), s5, 0x100);
        func_020abc04((char *)(req + 0x1c2), s6, 0x100);
    }
    if (s7 != 0)
        func_020abc04((char *)(req + 0x2c2), s7, 0x41);
    r = func_020a8b54(p, 0, req, &node, a10, a11, a12);
    if (r != 0)
        return r;
    r = func_020a60c4(p, node);
    if (r != 0) {
        node->f1c = r;
        func_020a8938(p, node);
        func_020a6fd0(p, 0);
        return r;
    }
    if (node->f8 != 0) {
        r = func_020a3f4c(p, node->f18);
        if (r != 0)
            return r;
    }
    return 0;
}

#pragma thumb reset
