#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 t[10];
    u8 n;
} UnkStruct_02043784;

BOOL RequestLimiter_TryAdd(UnkStruct_02043784 *o)
{
    u32 i;
    for (i = 0; i < 10; i++) {
        if (o->t[i] == 0) {
            o->t[i] = *(vu32 *)0x02fffc3c;
            o->n++;
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset
