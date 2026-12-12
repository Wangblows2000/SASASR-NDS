// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 type;      /* 0x00 */
    u8 pad1;
    u16 len;      /* 0x02 */
    u16 next;     /* 0x04 */
    u8 data[2];   /* 0x06 */
} W60Opt_02076fb4;

typedef struct {
    u8 pad0[4];
    u32 len;          /* 0x04 */
    char name[0x28];  /* 0x08 */
    u8 a[0x40];       /* 0x30 */
    u8 b[0x40];       /* 0x70 */
    u8 c[0x40];       /* 0xb0 */
    u8 d[0x40];       /* 0xf0 */
} W60Out_02076fb4;

u32 func_02077ce0(u16 v);
void func_02077bc4(void *dst, const void *src, u32 n);

s32 func_02076fb4(u8 *msg, W60Out_02076fb4 *o) {
    W60Opt_02076fb4 *p = (W60Opt_02076fb4 *)(msg + 6);
    u32 len;

    for (;;) {
        len = func_02077ce0(p->len);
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
            func_02077bc4(o->a, p->data, len);
            o->len = len;
            break;
        case 0x11:
        case 0x21:
            func_02077bc4(o->b, p->data, len);
            o->len = len;
            break;
        case 0x12:
        case 0x22:
            func_02077bc4(o->c, p->data, len);
            o->len = len;
            break;
        case 0x13:
        case 0x23:
            func_02077bc4(o->d, p->data, len);
            o->len = len;
            break;
        case 0x15:
        case 0x25:
            if (len != 0 && p->data[len - 1] != 0) {
                return -1;
            }
            func_02077bc4(o->name, p->data, len);
            break;
        default:
            return -1;
        }
        if (p->next == 0) {
            break;
        }
        p = (W60Opt_02076fb4 *)(msg + 6 + func_02077ce0(p->next));
    }
    return 0;
}

#pragma thumb reset
