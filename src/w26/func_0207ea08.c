#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x63];
    s8 x63;
    s8 x64;
} UnkStruct_02120280;
extern UnkStruct_02120280 *data_02120280;
extern s8 data_020fd87c[][4];
void func_0207e9ac(void);
void func_02089254(int se);

void func_0207ea08(int dir) {
    s8 old = data_02120280->x63;
    data_02120280->x63 = data_020fd87c[old][dir];
    if (data_02120280->x63 == 13 && (dir == 1 || dir == 3)) {
        data_02120280->x64 = old;
    } else if (data_02120280->x63 == -1) {
        if (data_02120280->x64 == 1 || data_02120280->x64 == 10) {
            data_02120280->x63 = 10;
        } else {
            data_02120280->x63 = 11;
        }
    } else if (data_02120280->x63 == -2) {
        if (data_02120280->x64 == 1 || data_02120280->x64 == 10) {
            data_02120280->x63 = 1;
        } else {
            data_02120280->x63 = 2;
        }
    }
    func_0207e9ac();
    func_02089254(8);
}

#pragma thumb reset
