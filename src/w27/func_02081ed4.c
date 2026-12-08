#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x40];
    u16 h40;        /* 0x40 */
    u8 pad42[0xf];
    u8 f51;         /* 0x51 */
    u8 f52;
    u8 f53;         /* 0x53 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;
s32 func_020cda5c(s32 a, s32 b);
void func_02088200(s32 mode, s32 a, s32 b, s32 c, s32 d);

void func_02081ed4(void) {
    s32 mode;
    s32 val = 0;
    data_021202f8.obj->h40 = (data_021202f8.obj->f51 - 4) * 0x1c;
    if (data_021202f8.obj->f51 <= 4) {
        mode = 0;
        data_021202f8.obj->f53 = 0;
    } else if (data_021202f8.obj->f51 <= 8) {
        mode = 1;
        data_021202f8.obj->f53 = 0x1f;
    } else {
        mode = 2;
        data_021202f8.obj->f53 = 0x37;
    }
    if (mode != 0) {
        val = func_020cda5c(data_021202f8.f2 * data_021202f8.obj->f53, data_021202f8.obj->h40);
    }
    func_02088200(mode, 0x55, 0xec, 0x3f, val);
}

#pragma thumb reset
