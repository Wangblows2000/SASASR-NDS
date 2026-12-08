#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *h;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    void *e;
    u32 f;
} UnkStruct_02129460;

extern UnkStruct_02129460 data_02129460;
extern u8 data_020fe444[];
extern u8 data_02113a68[];
s32 func_020d849c(void);
void *func_020cabbc(void *p, s32 n);

void func_020cb66c(void) {
    if (func_020d849c() == 2) {
        data_02129460.a = -1;
        data_02129460.b = 0;
        data_02129460.c = -1;
        data_02129460.d = 0;
    } else {
        data_02129460.a = 0;
        data_02129460.b = 0;
        data_02129460.c = 0;
        data_02129460.d = 0;
    }
    data_02129460.e = data_020fe444;
    data_02129460.f = 0x40;
    data_02129460.h = func_020cabbc(data_02113a68, 3);
}

#pragma thumb reset
