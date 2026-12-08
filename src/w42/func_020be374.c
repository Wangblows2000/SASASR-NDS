#include <nitro/types.h>

extern u8 data_02123fa0;
extern u8 data_02123fa8[0x14];

void func_020bf6c8(void *h);
void func_020bf700(void *h, const void *data, u32 n);
void func_020bf780(void *h, void *out);
s32 func_020d83fc(void);
void func_020d8410(s32 en);

#pragma thumb on
void func_020be374(const void *data, u32 n) {
    u8 sha[0x5c];
    s32 en;
    func_020bf6c8(sha);
    en = func_020d83fc();
    func_020bf700(sha, data_02123fa8, 0x14);
    func_020bf700(sha, data, n);
    func_020bf780(sha, data_02123fa8);
    func_020d8410(en);
    data_02123fa0 = 1;
}
#pragma thumb reset
