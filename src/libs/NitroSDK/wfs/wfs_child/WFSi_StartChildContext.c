#include <nitro/types.h>

typedef struct UnkStruct_020ddb4c {
    u8 pad000[0x2fc];
    u32 f2fc;   /* 0x2fc */
    s16 f300;   /* 0x300 */
    s16 f302;   /* 0x302 */
} UnkStruct_020ddb4c;

void WFSi_LoadTableSequence(UnkStruct_020ddb4c *p, u32 a);

#pragma thumb on

void WFSi_StartChildContext(UnkStruct_020ddb4c *p, const u32 *a) {
    u32 v = *a;
    p->f302 = 0;
    p->f300 = 0;
    p->f2fc = v;
    WFSi_LoadTableSequence(p, 0);
}

#pragma thumb reset
