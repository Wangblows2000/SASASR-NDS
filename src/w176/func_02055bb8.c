#include <nitro/types.h>

#pragma thumb on

typedef struct A { u8 pad[0xc]; s32 *val; s32 mode; } A;
typedef struct A2 { u8 pad[0xc]; u32 *val; s32 mode; } A2;
extern u8 data_02118c0c[];
void func_02064b14(void *o, s32 a, s32 b, s32 c, s32 d);

void func_02055bb8(s32 p0, A *p1) {
s32 *v = p1->val; func_02064b14(data_02118c0c, ((A2 *)p1)->val[0], v[1], v[2], v[3]);
}

#pragma thumb reset
