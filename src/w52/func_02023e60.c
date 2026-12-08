#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 a;
    u8 b;
} UnkPair_02023e60;

typedef struct {
    u8 pad0[8];
    u8 *f8;
    s32 fc;
    s32 f10;
} UnkObj_02023e60;

extern u8 *data_027e0064;
extern u8 *data_027e006c;
extern u8 *data_027e0074[];
extern UnkPair_02023e60 data_020ec398;
void func_02007af4(void *, s32, void *);
void func_02031f70(u8 *, s32, s32);

void func_02023e60(UnkObj_02023e60 *o) {
    s32 i;
    UnkPair_02023e60 t;

    for (i = 0; i < *(s32 *)(data_027e0064 + 0xb0c); i++) {
        o->f8 = data_027e0074[i];
        if (*(s32 *)(o->f8 + 0x834) == 0) {
            break;
        }
    }
    func_02007af4(*(void **)(data_027e006c + 0x4c), 9, NULL);
    func_02007af4(*(void **)(data_027e006c + 0x4c), 7, NULL);
    func_02007af4(*(void **)(data_027e006c + 0x4c), 0, NULL);
    t = data_020ec398;
    func_02007af4(*(void **)(data_027e006c + 0x4c), 1, &t);
    func_02007af4(*(void **)(data_027e006c + 0x4c), 5, NULL);
    {
        u8 *g = data_027e0064;
        if (*(s32 *)(g + 0xb20) == 0 || *(s32 *)(g + 0xb20) == -1) {
            *(s32 *)(g + 0xb20) = 0xe10;
        }
    }
    func_02031f70(data_027e006c, *(s32 *)(data_027e0064 + 0xb20), 1);
    *(s32 *)(data_027e0064 + 0xb10) = 0;
    o->fc = 0;
    o->f10 = 0;
}

#pragma thumb reset
