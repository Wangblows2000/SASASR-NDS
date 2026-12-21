#include <nitro/types.h>

typedef struct {
    u8 pad[7];
    u8 f7;
    u8 pad8[0x30 - 8];
    u8 f30;
} UnkStruct_02009bb0;

extern const u32 data_020ec2b8[];
extern const u32 data_020ec2a8[];
extern u8 data_02118c0c[];
void func_02064b14(void *a, u32 b, u32 c, u32 d, s32 e);
void func_02064b84(void *a, u32 b, s32 c);

#pragma thumb on
void func_02009bb0(UnkStruct_02009bb0 *s) {
    u8 i;
    s->f7 = 0;
    s->f30 = 0;
    for (i = 0; i < 5; i++) {
        func_02064b14(data_02118c0c, data_020ec2b8[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    for (i = 0; i < 4; i++) {
        func_02064b14(data_02118c0c, data_020ec2a8[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    func_02064b84(data_02118c0c, 0x2171f9fc, 1);
}
#pragma thumb reset
