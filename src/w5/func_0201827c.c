#include <nitro/types.h>
typedef struct { u32 f0; u32 f4; u32 f8; } UnkStruct_021149f8;
extern UnkStruct_021149f8 data_021149f8;
void func_020c65a8(void);

#pragma thumb on
void func_0201827c(void) {
    u32 v = *(vu32 *)0x02fffc3c;
    if (v != data_021149f8.f8) {
        func_020c65a8();
        data_021149f8.f8 = v;
    }
}
#pragma thumb reset
