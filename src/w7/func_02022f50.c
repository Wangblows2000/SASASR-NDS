#include <nitro/types.h>
#pragma thumb on
extern u8 *data_027e006c;
extern u8 *data_027e0064;
extern u8 *data_027e0074[];
void func_020211dc(void *);
void func_02007e44(void *, s32);
void func_02031f70(void *, u32, s32);
void func_0202d654(u8 *);
void func_0202d678(u8 *);
void func_0202d7a4(u8 *, s32);
typedef struct {
    u8 pad0[8];
    u8 *f8;
    u8 padc[0x214 - 0xc];
    s32 f214;
    s32 f218[6];
    s32 f230;
} UnkStruct_02022f50;
void func_02022f50(UnkStruct_02022f50 *p) {
    s32 i, j;
    func_020211dc(p);
    func_02031f70(data_027e006c, *(u32 *)(data_027e0064 + 0xb20), 1);
    func_02007e44(*(void **)(data_027e006c + 0x4c), 10);
    data_027e0064[0xbcb] = 1;
    for (i = 0; i < 6; i++) {
        p->f218[i] = 3;
    }
    p->f214 = *(s32 *)(data_027e006c + 0x774);
    p->f230 = 300;
    for (j = 0; j < p->f214; j++) {
        u8 *e = data_027e0074[j];
        if (e != p->f8 && *(s32 *)(e + 0x834) == 1) {
            func_0202d654(e);
        }
        func_0202d678(e);
        func_0202d7a4(e, p->f218[j]);
    }
}
#pragma thumb reset
