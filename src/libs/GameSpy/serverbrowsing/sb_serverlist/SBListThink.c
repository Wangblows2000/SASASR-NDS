#include <nitro/types.h>

#pragma thumb on

typedef struct {
    s32 state;
} UnkStruct_020b4e34;

void SBFreeDeadList(UnkStruct_020b4e34 *o);
int ProcessIncomingData(UnkStruct_020b4e34 *o);
int ProcessLanData(UnkStruct_020b4e34 *o);

int SBListThink(UnkStruct_020b4e34 *o) {
    SBFreeDeadList(o);
    switch (o->state) {
    case 2:
    case 3:
        return ProcessIncomingData(o);
    case 0:
        return ProcessLanData(o);
    case 1:
        break;
    }
    return 0;
}

#pragma thumb reset
