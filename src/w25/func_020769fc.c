#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 addr[6];
    u16 f6;
} UnkStruct_020769fc;

void func_02077bc4(void *dst, const void *src, u32 n);
u16 func_02077d0c(void);
u16 func_02077ca0(u16 v);

void func_020769fc(s32 n, UnkStruct_020769fc *e, const void *src) {
    s32 i;
    for (i = 0; i < n; i++) {
        func_02077bc4(e->addr, src, 6);
        e->f6 = func_02077d0c();
        e->f6 = func_02077ca0(*(volatile u16 *)&e->f6);
        e++;
    }
}

#pragma thumb reset
