#include <nitro/types.h>

#pragma thumb on

extern char *sTokenPos_sb_server;

char *mytok(char *s, s32 delim) {
    char *start;
    if (s != 0) {
        sTokenPos_sb_server = s;
    }
    start = sTokenPos_sb_server;
    while (sTokenPos_sb_server[0] != 0 && sTokenPos_sb_server[0] != delim) {
        sTokenPos_sb_server++;
    }
    if (sTokenPos_sb_server == start) {
        start = 0;
    }
    if (sTokenPos_sb_server[0] != 0) {
        *sTokenPos_sb_server++ = 0;
    }
    return start;
}

#pragma thumb reset
