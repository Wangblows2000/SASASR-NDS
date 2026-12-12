#include <nitro/types.h>

#pragma thumb on

typedef struct Node_020a6fd0 {
    u8 pad0[0x4c];
    struct Node_020a6fd0 *next;
} Node_020a6fd0;

extern char data_021108f4[];
extern char data_021107d0[];
extern char data_02110908[];

void func_020a57e0(void *p, void *buf, const char *s);
void func_020a57fc(void *p, void *buf, u32 v);
int func_020a5b34(u8 **p, s32 sock, void *buf, s32 *out, s32 a, const char *tag);
s32 func_0209bd20(s32 sock, s32 how);
s32 func_0209bd10(s32 sock);
BOOL func_0209e3d4(void);
void func_0209e930(void *p);
BOOL func_0209e9b4(void);
BOOL func_0209e9e8(void);
void func_0209e7fc(void);
void func_0209c69c(void *p);
void func_020a8c10(u8 **p, void *n);
void func_020a9420(u8 **p, Node_020a6fd0 *n);
BOOL func_020a9e84(u8 **p, void *cb, s32 arg);
BOOL func_020a6efc(u8 **p, void *it);

void func_020a6fd0(u8 **p, BOOL quit) {
    s32 tmp;
    u8 *o;
    s32 st;
    Node_020a6fd0 *n;
    Node_020a6fd0 *cur;
    o = *p;
    st = *(s32 *)(o + 0x1f4);
    if (st == 4)
        return;
    if (st != 0) {
        if (quit && st == 3) {
            func_020a57e0(p, o + 0x210, data_021108f4);
            func_020a57fc(p, o + 0x210, *(u32 *)(o + 0x198));
            func_020a57e0(p, o + 0x210, data_021107d0);
        }
        func_020a5b34(p, *(s32 *)(o + 0x1f0), o + 0x210, &tmp, 1, data_02110908);
        if (*(s32 *)(o + 0x1f0) != -1) {
            func_0209bd20(*(s32 *)(o + 0x1f0), 2);
            func_0209bd10(*(s32 *)(o + 0x1f0));
            *(s32 *)(o + 0x1f0) = -1;
        }
        *(s32 *)(o + 0x1f4) = 4;
        *(s32 *)(o + 0x19c) = 0;
        *(s32 *)(o + 0x1a0) = 0;
    }
    if (func_0209e3d4()) {
        func_0209e930(o + 0x220);
        if (func_0209e9b4() && func_0209e9e8())
            func_0209e7fc();
    }
    func_0209c69c(*(void **)(o + 0x1f8));
    *(void **)(o + 0x1f8) = 0;
    func_0209c69c(*(void **)(o + 0x208));
    *(void **)(o + 0x208) = 0;
    func_0209c69c(*(void **)(o + 0x210));
    *(void **)(o + 0x210) = 0;
    func_0209c69c(*(void **)(o + 0x5e0));
    *(void **)(o + 0x5e0) = 0;
    func_0209c69c(*(void **)(o + 0x5f0));
    *(void **)(o + 0x5f0) = 0;
    while (*(void **)(o + 0x5c4) != 0)
        func_020a8c10(p, *(void **)(o + 0x5c4));
    *(void **)(o + 0x5c4) = 0;
    n = *(Node_020a6fd0 **)(o + 0x5d4);
    while (n != 0) {
        cur = n;
        n = n->next;
        func_020a9420(p, cur);
    }
    *(void **)(o + 0x5d4) = 0;
    while (!func_020a9e84(p, func_020a6efc, 0))
        ;
}

#pragma thumb reset
