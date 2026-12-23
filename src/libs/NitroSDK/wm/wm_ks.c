#include <nitro/types.h>
#include "libs/NitroSDK/wm/wm_ks.h"
#include "libs/NitroSDK/wm/wm_ds.h"

#pragma thumb on

void WM_StartKeySharing(s32 p0, s32 p1) {
    ((s32 (*)())WM_StartDataSharing)(p0, p1, 0xffff, 2, 1);
}

void WM_EndKeySharing(void) {
    ((s32 (*)())WM_EndDataSharing)();
}

#pragma thumb reset

