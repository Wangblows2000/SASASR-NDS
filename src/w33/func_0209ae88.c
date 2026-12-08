#include <nitro/types.h>
#include <w33/darr.h>

#pragma thumb on

void func_020e12ac(void *dst, const void *src, u32 n);

void func_0209ae88(W33Arr *a, const void *elem, s32 n) {
    s32 last;
    if (a->count == a->capacity) {
        func_0209adc4(a);
    }
    a->count++;
    last = a->count - 1;
    if (n < last) {
        func_020e12ac(func_0209ae60(a, n + 1), func_0209ae60(a, n), (last - n) * a->elemSize);
    }
    func_0209ade0(a, elem, n);
}

#pragma thumb reset
