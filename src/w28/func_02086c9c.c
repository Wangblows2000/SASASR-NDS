#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
    void *f4[3];    /* 0x04 */
} UnkWork_0212032c;

typedef struct {
    u8 f0;
    u8 pad1[3];
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

typedef struct {
    u8 v[4];
} UnkTab4_02086c9c;

extern UnkStruct_0212032c data_0212032c;
extern UnkTab4_02086c9c data_020fdc20;
extern UnkTab4_02086c9c data_020fdc24;
void func_02088174(void *p, s32 a, s32 b);
s32 func_02088c6c(void);
void func_0208c8d8(void *p, s32 a, s32 b, s32 c);

void func_02086c9c(void) {
    UnkTab4_02086c9c a = data_020fdc20;
    UnkTab4_02086c9c b = data_020fdc24;
    s32 s;
    if (data_0212032c.f0 <= 3) {
        func_02088174(data_0212032c.f4->f0, a.v[data_0212032c.f0], a.v[data_0212032c.f0]);
        if (data_0212032c.f0 != 3) {
            s = func_02088c6c();
            if (s > 2) {
                s = 3;
            }
            func_0208c8d8(data_0212032c.f4->f4[data_0212032c.f0], -1, 0, b.v[s]);
        }
    }
}

#pragma thumb reset
