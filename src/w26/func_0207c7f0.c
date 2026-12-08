#include <nitro/types.h>

#pragma thumb on

void *func_0207c7b0(void *name);
void *func_0208c4dc(void *file, u32 *size, int align);
void func_020d752c(void *buf, u32 size);
void func_0208c580(void *buf);

void func_0207c7f0(void *name, void (*load)(void *buf, int offs, u32 size)) {
    u32 size;
    void *buf = func_0208c4dc(func_0207c7b0(name), &size, 4);
    func_020d752c(buf, size);
    load(buf, 0, size);
    func_0208c580(buf);
}

#pragma thumb reset
