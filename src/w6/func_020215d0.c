#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    u8 *f8;
} UnkStruct_020215d0;

extern void *data_021145fc;
s32 func_02021484(void *, s32);
void func_0200c468(void *, s32);
void func_020208e0(void *, s32, s32, s32);
void func_0205e0b4(u32, s32);
void func_0205e214(u32, s32 *);

void func_020215d0(UnkStruct_020215d0 *p, u8 flag) {
    s32 lvl;
    s32 cur;
    BOOL first;
    cur = *(s32 *)(p->f8 + 0x7e0);
    lvl = func_02021484(p, *(s32 *)(p->f8 + 0x7d0));
    first = FALSE;
    if (lvl == 0) {
        first = TRUE;
        lvl++;
        flag = FALSE;
    }
    if (lvl > cur && flag) {
        func_0200c468(data_021145fc, 8);
    }
    if (lvl != cur) {
        func_020208e0(p->f8 + 0x7b4, 10, lvl, 1);
        if (!first) {
            if (lvl > cur) {
                func_0205e0b4(0x0dc660dd, 0);
            } else if (lvl < cur) {
                s32 tmp = 0x800;
                func_0205e214(0x919ec5a3, &tmp);
                func_0205e0b4(0x919ec5a3, 0);
            }
        }
    }
}

#pragma thumb reset
