#include <nitro/types.h>

#pragma thumb on

typedef struct UnkCmd_020c9b84 {
    s32 result;    /* 0x00 */
    u32 type;      /* 0x04 */
    u8 pad8[0x10];
    u32 total;     /* 0x18 */
    u32 sect;      /* 0x1c */
    u32 sub;       /* 0x20 */
    u32 page;      /* 0x24 */
    u32 addrW;     /* 0x28 */
    u32 progW;     /* 0x2c */
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3c;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4c;
    u32 f50;
    u8 erase;      /* 0x54 */
    u8 pad55[3];
    u32 caps;      /* 0x58 */
} UnkCmd_020c9b84;

typedef struct UnkCard_020c9b84 {
    UnkCmd_020c9b84 *cmd;
} UnkCard_020c9b84;

extern UnkCard_020c9b84 cardi_common;
void MI_CpuFill8(void *dst, u32 v, u32 n);

void CARDi_IdentifyBackupCore(s32 type) {
    UnkCmd_020c9b84 *c = cardi_common.cmd;
    u32 size;
    u32 kind;
    u32 vendor;

    MI_CpuFill8(&c->total, 0, 0x48);
    c->type = type;
    c->caps = 0x203f;
    if (type == 0) {
        return;
    }
    size = 1 << (u8)(type >> 8);
    kind = (u8)type;
    vendor = (u8)(type >> 16);
    c->total = size;
    c->erase = 0xff;
    if (kind == 1) {
        switch (size) {
        case 0x200:
            c->page = 0x10;
            c->addrW = 1;
            c->progW = 5;
            c->erase = 0xf0;
            break;
        case 0x2000:
            c->page = 0x20;
            c->addrW = 2;
            c->progW = 5;
            c->erase = 0;
            break;
        case 0x10000:
            c->page = 0x80;
            c->addrW = 2;
            c->progW = 0xa;
            c->erase = 0;
            break;
        case 0x20000:
            c->page = 0x100;
            c->addrW = 3;
            c->progW = 5;
            c->erase = 0;
            break;
        default:
            goto fail;
        }
        c->sect = c->page;
        c->caps |= 0x40;
        c->caps |= 0x100;
        c->caps |= 0x200;
        c->caps |= 0x4000;
        return;
    } else if (kind == 2) {
        switch (size) {
        case 0x40000:
        case 0x80000:
        case 0x100000:
            c->f30 = 0x19;
            c->f34 = 300;
            c->f50 = 300;
            c->f40 = 5000;
            c->caps |= 0x80;
            c->caps |= 0x400;
            break;
        case 0x200000:
            c->f30 = 0x17;
            c->f34 = 300;
            c->f40 = 500;
            c->f44 = 5000;
            c->f38 = 10000;
            c->f3c = 60000;
            c->erase = 0;
            c->caps |= 0x80;
            c->caps |= 0x400;
            c->caps |= 0x1000;
            c->caps |= 0x4000;
            break;
        case 0x400000:
            c->f40 = 600;
            c->f44 = 3000;
            c->f48 = 70;
            c->f4c = 150;
            c->f38 = 23000;
            c->f3c = 800000;
            c->erase = 0;
            c->sub = 0x1000;
            c->caps |= 0x8000;
            c->caps |= 0x1000;
            c->caps |= 0x4000;
            break;
        case 0x800000:
            if (vendor == 0) {
                c->f40 = 1000;
                c->f44 = 3000;
                c->f38 = 68000;
                c->f3c = 160000;
                c->erase = 0;
                c->caps |= 0x1000;
                c->caps |= 0x4000;
            } else if (vendor == 1) {
                c->f40 = 1000;
                c->f44 = 3000;
                c->f38 = 68000;
                c->f3c = 160000;
                c->erase = 0x84;
                c->caps |= 0x1000;
                c->caps |= 0x4000;
            }
            break;
        default:
            goto fail;
        }
        c->sect = 0x10000;
        c->page = 0x100;
        c->addrW = 3;
        c->progW = 5;
        c->caps |= 0x40;
        c->caps |= 0x100;
        c->caps |= 0x200;
        c->caps |= 0x800;
        return;
    } else if (kind == 3) {
        if (size == 0x2000 || size == 0x8000) {
            c->page = size;
            c->sect = size;
            c->addrW = 2;
            c->erase = 0;
            c->caps |= 0x40;
            c->caps |= 0x100;
            c->caps |= 0x200;
            c->caps |= 0x4000;
            return;
        }
    }
fail:
    c->type = 0;
    c->total = 0;
    cardi_common.cmd->result = 3;
}

#pragma thumb reset
