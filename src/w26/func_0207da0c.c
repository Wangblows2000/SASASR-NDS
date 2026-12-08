#include <nitro/types.h>

#pragma thumb on

typedef struct { u16 x0; u16 x2; } UnkStruct_020fd620;
typedef struct {
    u8 pad0[0x114];
    void *x114;
    u8 pad118[0x121 - 0x118];
    s8 x121;
} UnkStruct_0212027c;
extern UnkStruct_0212027c *data_0212027c;
extern UnkStruct_020fd620 data_020fd620[];
extern UnkStruct_020fd620 data_020fd622[];
void *func_0208c84c(void *obj, int a);
void func_0208ca74(int a, int b, void *c);
void func_0208c9d8(void *obj, int a, int b);
void func_0208c940(void *obj, int a, int x, int y);

void func_0207da0c(void) {
    int c;
    switch (data_0212027c->x121) {
    case 0x2f:
        c = 0x42;
        break;
    case 0x30:
        c = 0x41;
        break;
    case 0x31:
        c = 0x43;
        break;
    case 0x32:
        c = 0x41;
        break;
    case 0x33:
    case 0x34:
        c = 0x45;
        break;
    default:
        c = 0x40;
        break;
    }
    func_0208ca74(0, c, func_0208c84c(data_0212027c->x114, 0));
    func_0208c9d8(data_0212027c->x114, -1, 2);
    func_0208c940(data_0212027c->x114, -1, data_020fd620[data_0212027c->x121].x0, data_020fd622[data_0212027c->x121].x0);
}

#pragma thumb reset
