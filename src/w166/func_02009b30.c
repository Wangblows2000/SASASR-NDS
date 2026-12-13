#include <nitro/types.h>

typedef struct {
    u32 a;
    u32 b;
} UnkPair_02009b30;

typedef struct {
    void *vt;
    u8 pad4[3];
    u8 f7;
    UnkPair_02009b30 arr1[5];
    u32 pad30;
    UnkPair_02009b30 arr2[4];
} UnkStruct_02009b30;

extern u8 data_021035a4[];
extern const u32 data_020ec2b8[];
extern const u32 data_020ec2a8[];
extern u8 data_02118c0c[];
void func_02064b14(void *a, u32 b, u32 c, u32 d, s32 e);
void func_02064ba8(void *a, u32 b, s32 c);

#pragma thumb on
UnkStruct_02009b30 *func_02009b30(UnkStruct_02009b30 *s) {
    u8 i;
    u8 j;
    s->vt = data_021035a4;
    s->f7 = 0;
    for (i = 0; i < 5; i++) {
        s->arr1[i].a = 0;
        s->arr1[i].b = 0;
        func_02064b14(data_02118c0c, data_020ec2b8[i], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    for (j = 0; j < 4; j++) {
        s->arr2[j].a = 0;
        s->arr2[j].b = 0;
        func_02064b14(data_02118c0c, data_020ec2a8[j], 0xd0c9cfcc, 0xd0c9cfcc, 0);
    }
    func_02064ba8(data_02118c0c, 0x2171f9fc, 1);
    return s;
}
#pragma thumb reset
