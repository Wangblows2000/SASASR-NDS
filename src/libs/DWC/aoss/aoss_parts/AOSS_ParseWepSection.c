// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss.h"

typedef struct W60Opt_02076fb4 W60Opt_02076fb4;

struct W60Opt_02076fb4 {
    u8 type;      /* 0x00 */
    u8 pad1;
    u16 len;      /* 0x02 */
    u16 next;     /* 0x04 */
    u8 data[2];   /* 0x06 */
};

#pragma thumb on

s32 AOSS_ParseWepSection(u8 *msg, W60Out_02076fb4 *o) {
    W60Opt_02076fb4 *p = (W60Opt_02076fb4 *)(msg + 6);
    u32 len;

    for (;;) {
        len = AOSS_NToHs(p->len);
        switch (p->type) {
        case 0x10:
        case 0x11:
        case 0x12:
        case 0x13:
            if (len > 5) {
                return -1;
            }
            break;
        case 0x20:
        case 0x21:
        case 0x22:
        case 0x23:
            if (len > 0xd) {
                return -1;
            }
            break;
        case 0x15:
        case 0x25:
            if (len > 0x21) {
                return -1;
            }
            break;
        }
        switch (p->type) {
        case 0x10:
        case 0x20:
            ((void (*)(void *, const void *, u32))AOSS_MemCpy)(o->a, p->data, len);
            o->len = len;
            break;
        case 0x11:
        case 0x21:
            ((void (*)(void *, const void *, u32))AOSS_MemCpy)(o->b, p->data, len);
            o->len = len;
            break;
        case 0x12:
        case 0x22:
            ((void (*)(void *, const void *, u32))AOSS_MemCpy)(o->c, p->data, len);
            o->len = len;
            break;
        case 0x13:
        case 0x23:
            ((void (*)(void *, const void *, u32))AOSS_MemCpy)(o->d, p->data, len);
            o->len = len;
            break;
        case 0x15:
        case 0x25:
            if (len != 0 && p->data[len - 1] != 0) {
                return -1;
            }
            ((void (*)(void *, const void *, u32))AOSS_MemCpy)(o->name, p->data, len);
            break;
        default:
            return -1;
        }
        if (p->next == 0) {
            break;
        }
        p = (W60Opt_02076fb4 *)(msg + 6 + AOSS_NToHs(p->next));
    }
    return 0;
}

#pragma thumb reset
