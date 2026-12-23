#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 t[10];
    u8 n;
} UnkStruct_020437b4;

void RequestLimiter_RemoveExpired(UnkStruct_020437b4 *o)
{
    u32 i;
    u32 now = *(vu32 *)0x02fffc3c;
    for (i = 0; i < 10; i++) {
        if (o->t[i] != 0 && o->t[i] < (now < 0x4650 ? 0 : now - 0x4650)) {
            o->n--;
            o->t[i] = 0;
        }
    }
}

#pragma thumb reset
