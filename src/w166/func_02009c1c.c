#include <nitro/types.h>

typedef struct {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x30 - 8];
    u8 f30;
} UnkStruct_02009c1c;

extern const u32 data_020ec2b8[];
extern const u32 data_020ec2a8[];
extern u8 data_02118c0c[];
void func_02064b14(void *a, u32 b, u32 c, u32 d, s32 e);

#pragma thumb on
void func_02009c1c(UnkStruct_02009c1c *s) {
    u8 i;
    u8 j;
    s->f7 = 0;
    s->f30 = 0;
    for (i = 0; i < 5; i++) {
        u32 h = data_020ec2b8[i];
        func_02064b14(data_02118c0c, h, 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    for (j = 0; j < 4; j++) {
        u32 h = data_020ec2a8[j];
        func_02064b14(data_02118c0c, h, 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
}
#pragma thumb reset
