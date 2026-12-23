#include <nitro/types.h>

#pragma thumb on

extern char *qr2_registered_key_list[];
extern char *data_021131c0;
s32 strcmp(const char *a, const char *b);

BOOL qr2_internal_is_master_only_key(const char *s) {
    if (strcmp(s, qr2_registered_key_list[31]) == 0 || strcmp(s, data_021131c0) == 0) {
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
