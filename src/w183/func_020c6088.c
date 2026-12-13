#include <nitro/types.h>
typedef struct { s32 a; volatile s32 busy; } UnkStruct_02126368;
extern UnkStruct_02126368 data_02126368;
#pragma thumb on
void func_020c6088(void) {
    while (data_02126368.busy != 0) {}
}
#pragma thumb reset
