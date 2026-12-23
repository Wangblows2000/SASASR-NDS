#include <nitro/types.h>
#include "engine/Graphics/Ui/UiObjectDefList.h"

#pragma thumb on

void UiObjectDefList_ctor(u8 *p0) {
    *(u32 *)p0 = 0;
    *(u32 *)((u8 *)p0 + 0x4) = 0;
}

void UiObjectDefList_dtor(void) {
}

#pragma thumb reset

