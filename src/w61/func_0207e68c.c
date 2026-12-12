#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x60];
    u8 x60;
    s8 x61;
    u8 pad62;
    s8 x63;
    u8 pad64[2];
    u8 x66;
    u8 x67;
    u8 x68;
    u8 x69;
} UnkStruct_02120280;

extern UnkStruct_02120280 *data_02120280;
extern u8 data_020fd7f6[];
extern u8 data_020fd7d3[];
extern u8 data_020fd7d0[];

BOOL func_0208d928(s32 key);
BOOL func_0208d8f8(s32 key);
BOOL func_0208d958(s32 key);
void func_0207ea08(s32 n);
void func_02089254(s32 se);

void func_0207e68c(void) {
    if (func_0208d928(0x20)) {
        func_0207ea08(0);
    }
    if (func_0208d928(0x40)) {
        func_0207ea08(1);
    }
    if (func_0208d928(0x10)) {
        func_0207ea08(2);
    }
    if (func_0208d928(0x80)) {
        func_0207ea08(3);
    }
    if (func_0208d8f8(1)) {
        UnkStruct_02120280 *p = data_02120280;
        s32 n = p->x63;
        if (n < 10) {
            if (p->x67 != 0) {
                p->x60 = data_020fd7f6[n];
            } else {
                func_02089254(9);
            }
            return;
        } else if (n - 10 < 2) {
            if ((n - 10 == 0 && p->x66 == 0) || (n - 10 == 1 && p->x68 == 0)) {
                func_02089254(9);
                return;
            }
            p->x60 = data_020fd7d3[(u32)(n - 10)];
            return;
        } else {
            p->x60 = data_020fd7d0[(u32)(n - 12)];
        }
    }
    if (func_0208d928(2)) {
        if (data_02120280->x66 == 0) {
            if (data_02120280->x69 == 0) {
                func_02089254(9);
                data_02120280->x69 = 1;
            }
            return;
        }
        data_02120280->x60 = 0x10;
    } else if (func_0208d958(2)) {
        data_02120280->x69 = 0;
    }
}

#pragma thumb reset
