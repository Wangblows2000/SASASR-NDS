#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x4c];
    u8 f4c[0x7e0];
    u32 f82c;
    u32 pad830[2];
    u32 f838;
    u32 f83c;
} UnkStruct_020b300c;

extern s32 data_02120e60;
void *func_0209c67c(u32 size);
void func_020b387c(void *p, u32 a, u32 b, u32 c, u32 d, s32 flag, void *cb, void *arg);
void func_020b2360(void *c, u32 a, u32 b, s32 flag, void *cb, void *arg);
void func_020b2e6c(void);
void func_020b2f9c(void);

UnkStruct_020b300c *func_020b300c(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 flag, u32 g, u32 h) {
    UnkStruct_020b300c *p;
    if (flag == 0 && data_02120e60 != 1) {
        return 0;
    }
    p = func_0209c67c(sizeof(UnkStruct_020b300c));
    if (p == 0) {
        return 0;
    }
    p->f838 = g;
    p->f83c = h;
    p->f82c = 0;
    func_020b387c(p->f4c, a, b, c, d, flag, func_020b2e6c, p);
    func_020b2360(p, e, f, flag, func_020b2f9c, p);
    return p;
}

#pragma thumb reset
