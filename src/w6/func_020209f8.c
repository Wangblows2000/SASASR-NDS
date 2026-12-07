#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a;
    u8 b;
} UnkPair_020209f8;

typedef struct {
    u8 pad0[4];
    u32 f4;
    u8 f8;
} UnkStruct_020209f8;

extern UnkPair_020209f8 data_020ec3a0;
extern u8 *data_027e006c;
extern u8 *data_027e0064;
void func_02007af4(void *, s32, void *);

void func_020209f8(UnkStruct_020209f8 *p) {
    UnkPair_020209f8 tmp;
    p->f8 = 0;
    tmp = data_020ec3a0;
    func_02007af4(*(void **)(data_027e006c + 0x4c), 1, &tmp);
    func_02007af4(*(void **)(data_027e006c + 0x4c), 2, NULL);
    func_02007af4(*(void **)(data_027e006c + 0x4c), 9, NULL);
    func_02007af4(*(void **)(data_027e006c + 0x4c), 7, NULL);
    func_02007af4(*(void **)(data_027e006c + 0x4c), 0, NULL);
    p->f4 = *(u32 *)(data_027e0064 + 0xb20);
}

#pragma thumb reset
