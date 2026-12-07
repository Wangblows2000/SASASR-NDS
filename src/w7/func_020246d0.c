#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e006c;
void func_0202d7a4(u8 *, s32);
void func_0202b428(u8 *, s32, s32);
s32 func_02031f28(void *);
typedef struct { u8 pad[0x10]; s32 f10[1]; } UnkStruct_020246d0;
s32 func_020246d0(UnkStruct_020246d0 *p, u8 *e, u8 *q) {
    if (*(s32 *)(q + 0xa0) == 15) return 0;
    if (*(s32 *)(e + 0x834) == 2) return 0;
    if (e[0xacc] == 0) {
        if (p->f10[*(s32 *)(e + 0x69c)] > 0) {
            p->f10[*(s32 *)(e + 0x69c)]--;
            func_0202d7a4(e, p->f10[*(s32 *)(e + 0x69c)]);
            if (p->f10[*(s32 *)(e + 0x69c)] == 0) {
                func_0202b428(e, 1, 1);
                e[0x810] = 0;
                e[0xace] = 1;
                func_02031f28(data_027e006c);
            }
        }
    }
    return 0;
}
#pragma thumb reset
