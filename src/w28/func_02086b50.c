#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 x;
    u16 y;
} UnkPos_020fdb98;

typedef struct {
    void *f0;
    void *f4[3];    /* 0x04 */
    void *f10[3];   /* 0x10 */
} UnkWork_0212032c;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

extern UnkStruct_0212032c data_0212032c;
extern UnkPos_020fdb98 data_020fdb98[];
extern UnkPos_020fdb98 data_020fdb9a[];
void *func_0208c84c(void *p, s32 a);
void func_0208ca74(s32 a, s32 b, void *c);
void func_0208c940(void *p, s32 a, s32 x, s32 y);
void func_0208c9d8(void *p, s32 a, s32 b);

void func_02086b50(void) {
    s32 j = data_0212032c.f0 - 4;
    s32 k;
    func_0208ca74(0, 0x32, func_0208c84c(data_0212032c.f4->f10[j], 0));
    k = j + 3;
    func_0208c940(data_0212032c.f4->f10[j], -1, data_020fdb98[k].x, data_020fdb9a[k].x);
    func_0208c9d8(data_0212032c.f4->f10[j], -1, 3);
}

#pragma thumb reset
