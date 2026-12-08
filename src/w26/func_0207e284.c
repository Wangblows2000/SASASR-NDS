#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 pad0[0x40]; void *x40; } UnkStruct_02120280;
extern UnkStruct_02120280 *data_02120280;
void func_0208ca1c(void *obj, int a, int *x, int *y);
void func_0207e7a8(int a, int y);
void func_0207e9ac(void);
void func_0208e3c4(void *task, void (*fn)(void *));
void func_0207e2d0(void *task);

void func_0207e284(void *task) {
    int x;
    int y;
    func_0208ca1c(data_02120280->x40, 0, &x, &y);
    y -= 0xc;
    if (y > 0xaa) {
        func_0207e7a8(4, y);
        return;
    }
    func_0207e7a8(4, 0xaa);
    func_0207e9ac();
    func_0208e3c4(task, func_0207e2d0);
}

#pragma thumb reset
