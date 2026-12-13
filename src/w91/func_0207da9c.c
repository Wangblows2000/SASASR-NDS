#include <nitro/types.h>

typedef struct {
    u8 pad0[0x120];
    s8 x120;
    s8 x121;
} UnkStruct_0212027c;

extern UnkStruct_0212027c *data_0212027c;
extern s8 data_020fd6f4[][4];

void func_0207da0c(void);
void func_02089254(s32 se);

#pragma thumb on
void func_0207da9c(int dir)
{
    int old;
    int cur;

    old = data_0212027c->x121;
    data_0212027c->x121 = data_020fd6f4[old][dir];
    cur = data_0212027c->x121;
    if (cur == 0x2e && dir == 3) {
        data_0212027c->x120 = old;
    } else if (cur == 0x33 && (dir == 1 || dir == 3)) {
        data_0212027c->x120 = old;
    } else if (cur == 0x34 && (dir == 1 || dir == 3)) {
        if (old != 0x2e) {
            data_0212027c->x120 = old;
        }
    } else if (cur == -1) {
        if (data_0212027c->x120 == 0x23 || data_0212027c->x120 == 0x32) {
            data_0212027c->x121 = 0x23;
        } else {
            data_0212027c->x121 = 0x22;
        }
    } else if (cur == -2) {
        switch (data_0212027c->x120) {
        case 0:
        case 0x31:
            data_0212027c->x121 = 0x31;
            break;
        case 1:
        case 0x24:
            data_0212027c->x121 = 0x24;
            break;
        case 3:
        case 0x26:
            data_0212027c->x121 = 0x26;
            break;
        case 4:
        case 0x27:
            data_0212027c->x121 = 0x27;
            break;
        case 5:
        case 0x28:
            data_0212027c->x121 = 0x28;
            break;
        default:
            data_0212027c->x121 = 0x25;
            break;
        }
    } else if (cur == -3) {
        switch (data_0212027c->x120) {
        case 6:
        case 0x29:
            data_0212027c->x121 = 0x29;
            break;
        case 7:
        case 0x2a:
            data_0212027c->x121 = 0x2a;
            break;
        case 9:
        case 0x2c:
            data_0212027c->x121 = 0x2c;
            break;
        case 10:
        case 0x2d:
            data_0212027c->x121 = 0x2d;
            break;
        case 11:
        case 0x22:
        case 0x23:
        case 0x32:
            data_0212027c->x121 = 0x2e;
            break;
        default:
            data_0212027c->x121 = 0x2b;
            break;
        }
    } else if (cur == -4) {
        switch (data_0212027c->x120) {
        case 0:
        case 0x31:
            data_0212027c->x121 = 0;
            break;
        case 1:
        case 0x24:
            data_0212027c->x121 = 1;
            break;
        case 3:
        case 0x26:
            data_0212027c->x121 = 3;
            break;
        case 4:
        case 0x27:
            data_0212027c->x121 = 4;
            break;
        case 5:
        case 0x28:
            data_0212027c->x121 = 5;
            break;
        default:
            data_0212027c->x121 = 2;
            break;
        }
    } else if (cur == -5) {
        switch (data_0212027c->x120) {
        case 6:
        case 0x29:
            data_0212027c->x121 = 6;
            break;
        case 7:
        case 0x2a:
            data_0212027c->x121 = 7;
            break;
        case 9:
        case 0x2c:
            data_0212027c->x121 = 9;
            break;
        case 10:
        case 0x2d:
            data_0212027c->x121 = 10;
            break;
        case 11:
        case 0x22:
            data_0212027c->x121 = 11;
            break;
        case 0x23:
        case 0x32:
            data_0212027c->x121 = 0x32;
            break;
        default:
            data_0212027c->x121 = 8;
            break;
        }
    }
    func_0207da0c();
    func_02089254(8);
}
#pragma thumb reset
