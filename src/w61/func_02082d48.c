#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 x0;
    u32 *x4;
    u8 x8[0x21];
    u8 x29;
    u8 x2a;
} UnkStruct_02120300;

extern UnkStruct_02120300 *data_02120300;

s32 func_0207cf08(void);
void func_02089254(s32 se);
void func_0207cf18(s32 a);
void func_0207cf2c(s32 a);
void func_0207f11c(void (*fn)(void));
BOOL func_02083158(void);
void func_02082fd4(void);
void func_02083064(void);
void func_02082e64(void);

void func_02082d48(void) {
    s32 c = func_0207cf08();

    switch (c) {
    case 0x80:
        if (data_02120300->x29 != 0) {
            func_02089254(3);
            data_02120300->x29--;
            data_02120300->x8[data_02120300->x29] = 0;
            if (data_02120300->x29 == 0) {
                func_0207cf18(0);
            }
            func_0207cf2c(1);
        }
        break;
    case 0x82:
        func_02089254(7);
        data_02120300->x2a = 0;
        func_0207f11c(func_02082e64);
        return;
    case 0x83:
        if (func_02083158()) {
            func_02089254(6);
            data_02120300->x2a = 1;
        } else {
            data_02120300->x2a = 2;
            func_02089254(9);
        }
        *data_02120300->x4 = (*data_02120300->x4 & 0xc1fffcff) | 0x200;
        func_0207f11c(func_02082e64);
        return;
    case 0:
        break;
    case 0xe01d:
    default:
        if (data_02120300->x29 != 0x20) {
            func_02089254(1);
            data_02120300->x8[data_02120300->x29] = c;
            data_02120300->x29++;
            func_0207cf18(1);
            if (data_02120300->x29 == 0x20) {
                func_0207cf2c(0);
            }
        }
        break;
    }
    func_02082fd4();
    func_02083064();
}

#pragma thumb reset
