#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x94];
    s8 f94;
} UnkStruct_0205a430;

extern BOOL iSAL1_Channel_Pause(UnkStruct_0205a430 *p);
extern void SND_StopTimer(u32 a, u32 b, u32 c, u32 d);
extern void SND_FlushCommand(u32 a);

BOOL iSAL1_Channel_DS_Pause(UnkStruct_0205a430 *p) {
    BOOL r = iSAL1_Channel_Pause(p);
    if (r != 0) {
        return r;
    }
    SND_StopTimer(1 << p->f94, 0, 0, 0);
    SND_FlushCommand(0);
    return FALSE;
}

#pragma thumb reset
