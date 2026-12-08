#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    s32 f4;
    u32 f8;
} UnkStruct_0211bfa4;

extern UnkStruct_0211bfa4 data_0211bfa4;
extern u8 data_0211bfc0[];
extern u8 data_0211c008[];
s32 func_02071310(void);
void func_02071344(s32 *out);
void func_020712a8(void);
void func_02071ab8(void);
s32 func_0207112c(void *a, void *b);

void func_02071b48(void) {
    s32 a[0x71];
    s32 b[0x71];
    s32 v;
    s32 r = func_02071310();
    if (r == 0x15) {
        func_02071344(a);
        if (a[0] == 20002) {
            func_020712a8();
            func_02071ab8();
            if (func_0207112c(data_0211bfc0, data_0211c008) == 0) {
                return;
            }
            v = -20100;
        } else {
            data_0211bfa4.f0 = 1;
            data_0211bfa4.f8 = 1;
            return;
        }
    } else if (r != 0) {
        func_02071344(b);
        func_020712a8();
        v = b[0];
    } else {
        return;
    }
    data_0211bfa4.f0 = 1;
    data_0211bfa4.f8 = 0;
    data_0211bfa4.f4 = v;
}

#pragma thumb reset
