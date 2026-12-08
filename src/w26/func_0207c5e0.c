#include <nitro/types.h>

#pragma thumb on

typedef struct { void *obj[2]; void *x8; } UnkStruct_02120228;
extern UnkStruct_02120228 *data_02120228;
void func_0208ca1c(void *obj, int a, int *x, int *y);
void func_0207c420(int y);
void func_0208e3c4(void *task, void (*fn)(void *));
void func_0207c61c(void *task);

void func_0207c5e0(void *task) {
    int x;
    int y;
    func_0208ca1c(data_02120228->x8, 0, &x, &y);
    y += 4;
    func_0207c420(y);
    if (y >= 0xc0) {
        func_0208e3c4(task, func_0207c61c);
    }
}

#pragma thumb reset
