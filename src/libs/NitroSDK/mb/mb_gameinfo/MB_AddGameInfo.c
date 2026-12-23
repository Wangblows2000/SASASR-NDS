#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

void MB_AddGameInfo(u8 *node) {
    u8 *p = sGameInfoList_mb_gameinfo.list;
    if (p == NULL) {
        sGameInfoList_mb_gameinfo.list = node;
    } else {
        while (*(u8 **)(p + 0x4bc) != NULL) {
            p = *(u8 **)(p + 0x4bc);
        }
        *(u8 **)(p + 0x4bc) = node;
    }
    *(u8 **)(node + 0x4bc) = NULL;
}

#pragma thumb reset
