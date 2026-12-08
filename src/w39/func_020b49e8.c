#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020b49e8 UnkStruct_020b49e8;
typedef void (*Cb_020b49e8)(UnkStruct_020b49e8 *o, int ev, void *a, void *ud);
struct UnkStruct_020b49e8 {
    u8 pad0[0x488];
    Cb_020b49e8 cb;
    u8 pad48c[0x494 - 0x48c];
    void *ud;
};

void func_020b40b4(UnkStruct_020b49e8 *o, u8 *p, int n, u32 *a, u16 *b);
int func_020b36a0(UnkStruct_020b49e8 *o, u32 a, u16 b);
void *func_020b2ddc(UnkStruct_020b49e8 *o, u32 a, u16 b);
BOOL func_020b2e58(void *e);
void *func_020b3754(UnkStruct_020b49e8 *o, int idx);
int func_020b40f8(UnkStruct_020b49e8 *o, void *e, u8 *p, int n, int z);
void func_020b3640(UnkStruct_020b49e8 *o, void *e);

int func_020b49e8(UnkStruct_020b49e8 *o, u8 *p, int n) {
    u32 a;
    u16 b;
    void *e;
    int idx;
    if (n < 5) {
        return 4;
    }
    func_020b40b4(o, p, n, &a, &b);
    idx = func_020b36a0(o, a, b);
    if (idx == -1) {
        e = func_020b2ddc(o, a, b);
        if (func_020b2e58(e)) {
            return 5;
        }
    } else {
        e = func_020b3754(o, idx);
    }
    if (func_020b40f8(o, e, p, n, 0) < 0) {
        return 4;
    }
    if (idx == -1) {
        func_020b3640(o, e);
    }
    o->cb(o, 1, e, o->ud);
    return 0;
}

#pragma thumb reset
