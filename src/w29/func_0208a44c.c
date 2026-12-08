#include <nitro/types.h>
#include <w29/obj378.h>

#pragma thumb on

void func_0208ca1c(u32 h, s32 a, s32 *y, s32 *x);
void func_0208a254(s32 x);
void func_0208e3c4(void *task, void (*fn)(void *));
void func_0208a4a0(void *task);
void func_0208a4d8(void *task);

void func_0208a44c(void *task) {
    s32 y;
    s32 x;
    func_0208ca1c(data_02120378->f0, 0, &y, &x);
    x += 12;
    func_0208a254(x);
    if (x >= 0xc0) {
        if (data_02120378->f1e) {
            func_0208e3c4(task, func_0208a4a0);
        } else {
            func_0208e3c4(task, func_0208a4d8);
        }
    }
}

#pragma thumb reset
