/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 Entity_Init();

s32 TriggerLocator_Init(void) {
    Entity_Init();
    return 1;
}

#pragma thumb reset
