#include <nitro/types.h>
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} UnkStruct_0211aea8;
extern UnkStruct_0211aea8 data_0211aea8;
extern u8 data_0211aef4[];
void func_020cd6d4(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, void *h);
void func_0206918c(void);
void func_02067bd0(void) {
    data_0211aea8.f4 = -0x1000;
    data_0211aea8.f0 = 0x1000;
    data_0211aea8.f8 = 999999;
    func_020cd6d4(0, 0xc00, 0, 0x1000, 0x1000, 0x64000, 0x1000, data_0211aef4);
    func_0206918c();
}
