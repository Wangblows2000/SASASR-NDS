#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[0x44]; s32 n; u8 pad48[0xd8]; s32 arr[5]; } UnkSub_0204da00;
typedef struct { u8 pad[0xacc]; UnkSub_0204da00 sub; } UnkG_0204da00;
typedef struct { u8 pad[0x14]; u8 f14[8]; } UnkMsg_0204da00;
extern UnkG_0204da00 *data_027e0064;
void func_0206c68c(void *, s32);
void func_0204da00(void *o, UnkMsg_0204da00 *m) {
    s32 sum;
    s32 i;
    s32 n;
    UnkSub_0204da00 *s;
    s = &data_027e0064->sub;
    n = s->n;
    if (n > 5) {
        n = 5;
    }
    sum = 0;
    for (i = 0; i < n; i++) {
        sum += s->arr[i];
    }
    func_0206c68c(m->f14, sum);
}
#pragma thumb reset
