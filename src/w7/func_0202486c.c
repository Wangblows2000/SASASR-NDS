#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e006c;
void func_0202d7a4(u8 *, s32);
void func_0202b428(u8 *, s32, s32);
s32 func_02031f28(void *);
void func_02007654(void *, u32, s32, s32);
typedef struct { u8 pad[0x10]; s32 f10[1]; } UnkStruct_0202486c;
void func_0202486c(UnkStruct_0202486c *p, u8 *q, u8 *e) {
    if (q[0x3c] != p->f10[*(s32 *)(e + 0x69c)]) {
        p->f10[*(s32 *)(e + 0x69c)] = q[0x3c];
        func_0202d7a4(e, p->f10[*(s32 *)(e + 0x69c)]);
        if (p->f10[*(s32 *)(e + 0x69c)] == 0 && e[0xacc] == 0) {
            func_0202b428(e, 1, 1);
            e[0x810] = 0;
            e[0xace] = 1;
            if (e[0x975] == 0) {
                e[0x975] = 1;
                e[0x7e8] = 0;
                func_0202d7a4(e, 0);
                e[0x810] = 0;
            }
            if (func_02031f28(data_027e006c) > 1) {
                func_02007654(*(void **)(data_027e006c + 0x4c), 0xe35153f9, *(s32 *)(e + 0xba0) - 100, 60);
            }
        }
    }
}
#pragma thumb reset
