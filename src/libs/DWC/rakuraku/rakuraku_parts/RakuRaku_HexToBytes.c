// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "game/Menu/ScriptSystem.h"

#pragma thumb on

BOOL RakuRaku_HexToBytes(u8 *out, const char *s, int len) {
    int c;
    int acc;
    int i;
    acc = 0;
    i = 0;
    while (i < len) {
        c = s[i];
        switch (c) {
        case '0': case '1': case '2': case '3': case '4':
        case '5': case '6': case '7': case '8': case '9':
            acc += c - '0';
            break;
        case 'a': case 'b': case 'c': case 'd': case 'e': case 'f':
            acc += c - 'a' + 10;
            break;
        case 'A': case 'B': case 'C': case 'D': case 'E': case 'F':
            acc += c - 'A' + 10;
            break;
        default:
            return FALSE;
        }
        if (i % 2 == 0) {
            acc <<= 4;
        } else {
            out[i / 2] = acc;
            acc = 0;
        }
        i++;
    }
    return TRUE;
}

#pragma thumb reset
