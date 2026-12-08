#include <nitro/types.h>

typedef struct {
    u8 pad0[0xc];
    u32 f0c;
    u32 f10;
    u32 f14;
    u32 f18;
} UnkVramState_020c0d74;

extern UnkVramState_020c0d74 data_02124148;
extern void *data_0211399c;
extern void *data_021139a0;

void func_020c0e54(void);
u32 func_020c0dac();
void func_020c0e08();

#pragma thumb on
void func_020c0d74(u32 a, u32 b, u32 c, u32 d, BOOL useDefault) {
    data_02124148.f0c = a;
    data_02124148.f10 = b;
    data_02124148.f14 = c;
    data_02124148.f18 = d;
    func_020c0e54();
    if (useDefault) {
        data_0211399c = (void *)func_020c0dac;
        data_021139a0 = (void *)func_020c0e08;
    }
}
#pragma thumb reset
