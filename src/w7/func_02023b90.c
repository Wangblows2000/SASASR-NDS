#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e006c;
extern u8 *data_027e0074[];
void func_02031f28(void *);
void func_02031f70(void *, s32, s32);
void func_02030c44(void *, s32);
void func_02007898(void *);
void func_0200da38(void *, u32);
void func_02031f9c(void *, u8 *);
typedef struct { u8 pad[8]; u8 *f8; } UnkStruct_02023b90;
void func_02023b90(UnkStruct_02023b90 *p) {
    s32 i;
    func_02031f28(data_027e006c);
    for (i = 0; i < *(s32 *)(data_027e006c + 0x774); i++) {
        u8 *e = data_027e0074[i];
        if (e[0xacc] != 0) {
            if (data_027e006c[0x785] == 0) {
                data_027e006c[0x785] = 1;
                func_02031f70(data_027e006c, 0x708, 0);
            }
            if (e == p->f8) {
                func_02030c44(data_027e006c, 3);
                func_02007898(*(void **)(data_027e006c + 0x4c));
                func_0200da38(*(void **)(data_027e006c + 0x58), *(u32 *)(e + 0xb58));
                func_02031f9c(data_027e006c, e);
            }
        }
    }
}
#pragma thumb reset
