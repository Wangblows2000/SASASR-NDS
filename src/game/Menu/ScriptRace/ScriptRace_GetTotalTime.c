#include <nitro/types.h>
#pragma thumb on
typedef struct { u8 pad[0x44]; s32 n; u8 pad48[0xd8]; s32 arr[5]; } UnkSub_0204da00;
typedef struct { u8 pad[0xacc]; UnkSub_0204da00 sub; } UnkG_0204da00;
typedef struct { u8 pad[0x14]; u8 f14[8]; } UnkMsg_0204da00;
extern UnkG_0204da00 *gGameData;
void ScriptVariant_SetUlong(void *, s32);
void ScriptRace_GetTotalTime(void *o, UnkMsg_0204da00 *m) {
    s32 sum;
    s32 i;
    s32 n;
    UnkSub_0204da00 *s;
    s = &gGameData->sub;
    n = s->n;
    if (n > 5) {
        n = 5;
    }
    sum = 0;
    for (i = 0; i < n; i++) {
        sum += s->arr[i];
    }
    ScriptVariant_SetUlong(m->f14, sum);
}
#pragma thumb reset
