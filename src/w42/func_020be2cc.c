#include <nitro/types.h>

typedef struct {
    u64 x;
    u64 mul;
    u64 add;
} UnkLcg_020be2cc;

extern u8 data_02123fa0;
extern u8 data_02123fa8[0x14];
extern UnkLcg_020be2cc data_02121e50;

void func_020bf6c8(void *h);
void func_020bf700(void *h, const void *data, u32 n);
void func_020bf7c8(void *h, void *out);
s32 func_020d83fc(void);
void func_020d8410(s32 en);
void func_020be374(const void *data, u32 n);

#pragma thumb on
void func_020be2cc(u8 *out, s32 len) {
    u8 sha[0x5c];
    u8 digest[0x14];
    u32 v;
    s32 i;
    s32 j;
    s32 k;
    s32 en;
    u32 c;
    if (!data_02123fa0) {
        data_02121e50.x = data_02121e50.mul * data_02121e50.x + data_02121e50.add;
        v = (u32)(data_02121e50.x >> 32);
        func_020be374(&v, 4);
    }
    i = 0x14;
    for (j = 0; j < len; i++) {
        if (i == 0x14) {
            func_020bf6c8(sha);
            en = func_020d83fc();
            func_020bf700(sha, data_02123fa8, 0x14);
            func_020bf7c8(sha, digest);
            c = 1;
            for (k = 0x13; k >= 0; k--) {
                v = data_02123fa8[k] + digest[k] + c;
                data_02123fa8[k] = v;
                c = v >> 8;
            }
            func_020d8410(en);
            i = 0;
        }
        if (digest[i] != 0)
            out[j++] = digest[i];
    }
}
#pragma thumb reset
