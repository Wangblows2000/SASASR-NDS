#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e006c;
extern u8 *data_027e0074[];
void func_0202b428(u8 *, s32, s32);
typedef struct { u8 pad[8]; u8 *f8; } UnkStruct_02023aa8;
void func_02023aa8(UnkStruct_02023aa8 *p) {
    s32 i;
    for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
        u8 *e = data_027e0074[i];
        if (e[0xacc] == 0) {
            func_0202b428(e, 0, 1);
        }
    }
    p->f8[0xace] = 1;
}
#pragma thumb reset
