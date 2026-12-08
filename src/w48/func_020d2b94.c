#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

void func_020d2b94(u8 *node) {
    u8 *p = data_0212954c.list;
    if (p == NULL) {
        data_0212954c.list = node;
    } else {
        while (*(u8 **)(p + 0x4bc) != NULL) {
            p = *(u8 **)(p + 0x4bc);
        }
        *(u8 **)(p + 0x4bc) = node;
    }
    *(u8 **)(node + 0x4bc) = NULL;
}

#pragma thumb reset
