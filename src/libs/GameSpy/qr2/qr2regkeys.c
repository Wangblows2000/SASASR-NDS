#include <nitro/types.h>
#include "libs/GameSpy/qr2/qr2regkeys.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/MSL/common/string.h"

#pragma thumb on

BOOL qr2_internal_is_master_only_key(const char *s) {
    if (strcmp(s, qr2_registered_key_list[31]) == 0 || strcmp(s, data_021131c0) == 0) {
        return TRUE;
    }
    return FALSE;
}

void qr2_register_keyA(s32 idx, char *s) {
    gsDebugFormat(3, 4, 0x40, data_02113538);
    if (idx < 50 || idx > 254) {
        gsDebugFormat(3, 4, 2, data_02113550, idx, s);
        return;
    }
    gsDebugFormat(3, 4, 0x10, data_0211357c, idx, s);
    qr2_registered_key_list[idx] = s;
}

#pragma thumb reset

