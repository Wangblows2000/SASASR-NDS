#include <nitro/types.h>

#pragma thumb on

typedef struct { u16 x0; u16 x2; } UnkStruct_020fd844;
typedef struct {
    u8 pad0[0x58];
    void *x58;
    u8 pad5c[0x63 - 0x5c];
    s8 x63;
} UnkStruct_02120280;
extern UnkStruct_02120280 *data_02120280;
extern UnkStruct_020fd844 data_020fd844[];
extern UnkStruct_020fd844 data_020fd846[];
void *func_0208c84c(void *obj, int a);
void func_0208ca74(int a, int b, void *c);
void func_0208c9d8(void *obj, int a, int b);
void func_0208c940(void *obj, int a, int x, int y);

void func_0207e9ac(void) {
    int c = 0x44;
    if (data_02120280->x63 > 11) {
        c = 0x45;
    }
    func_0208ca74(0, c, func_0208c84c(data_02120280->x58, 0));
    func_0208c9d8(data_02120280->x58, -1, 2);
    func_0208c940(data_02120280->x58, -1, data_020fd844[data_02120280->x63].x0, data_020fd846[data_02120280->x63].x0);
}

#pragma thumb reset
