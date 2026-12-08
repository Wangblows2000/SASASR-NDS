#include <nitro/types.h>
#include <w29/slot364.h>

#pragma thumb on

typedef struct {
    u8 f0[0x14];
} UnkTmp_w29_14;

void func_020d5040(u16 v, void *dst, u32 size);
void func_020749d4(UnkTmp_w29_14 *t);
void *func_020744f0(UnkTmp_w29_14 *t);
void func_020d5208(const void *src, void *dst, u32 n);
void func_02089068(s32 i);

void func_02089000(void) {
    UnkTmp_w29_14 tmp;
    s32 i;
    void *p;
    func_020d5040(0, data_02120364->s, sizeof(UnkSlot_w29_100) * 4);
    for (i = 0; i < 3; i++) {
        data_02120364->s[i].b.fe7 = 0xff;
    }
    func_020749d4(&tmp);
    p = func_020744f0(&tmp);
    for (i = 0; i < 2; i++) {
        func_020d5208(p, data_02120364->s[i].u.ff0, 0xe);
    }
    for (i = 0; i < 4; i++) {
        func_02089068(i);
    }
}

#pragma thumb reset
