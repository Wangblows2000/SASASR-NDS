#include <nitro/types.h>

#pragma thumb on

typedef struct {
    const char *s[2];
} UnkStrs_020b29e4;

extern UnkStrs_020b29e4 sInvalidKeys_sb_server;
s32 strcmp(const char *a, const char *b);

BOOL CheckValidKey(const char *s) {
    UnkStrs_020b29e4 t = sInvalidKeys_sb_server;
    u32 i;
    for (i = 0; i < 2; i++) {
        if (strcmp(s, t.s[i]) == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

#pragma thumb reset
