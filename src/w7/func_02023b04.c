#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 a; u8 b; } UnkPair_02023b04;
extern UnkPair_02023b04 data_020ec394;
extern u8 *data_027e0064;
extern u8 *data_027e006c;
extern u8 *data_027e0074[];
void func_02007af4(void *, s32, void *);
typedef struct { u8 pad[8]; u8 *f8; u8 fc; } UnkStruct_02023b04;
void func_02023b04(UnkStruct_02023b04 *p) {
    UnkPair_02023b04 tmp;
    s32 i;
    for (i = 0; i < *(s32 *)(data_027e0064 + 0xb0c); i++) {
        p->f8 = data_027e0074[i];
        if (*(s32 *)(p->f8 + 0x834) == 0) break;
    }
    p->fc = 0;
    func_02007af4(*(void **)(data_027e006c + 0x4c), 9, NULL);
    tmp = data_020ec394;
    func_02007af4(*(void **)(data_027e006c + 0x4c), 1, &tmp);
    func_02007af4(*(void **)(data_027e006c + 0x4c), 7, NULL);
    func_02007af4(*(void **)(data_027e006c + 0x4c), 0, NULL);
}
#pragma thumb reset
