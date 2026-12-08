#include <nitro/types.h>

#pragma thumb on

typedef void (*FreeFn)(u32 a, void *p, u32 c);
void func_02072d8c(u8 *o, void *p, u32 n);
void func_020728fc(u8 *o, void *p);
void func_020d5174(void *p, u32 v, u32 n);

void func_02072610(u8 *o) {
    FreeFn fn = *(FreeFn *)(o + 0x1014);
    if (o == NULL) {
        return;
    }
    func_02072d8c(o, o + 0x1a74, 0x20);
    func_020728fc(o, o + 0x1a44);
    func_020728fc(o, o + 0x1a34);
    if (*(void **)(o + 0x1a08) != NULL) {
        fn(0, *(void **)(o + 0x1a08), 0);
        *(void **)(o + 0x1a08) = NULL;
    }
    if (*(void **)(o + 0x1a0c) != NULL) {
        fn(0, *(void **)(o + 0x1a0c), 0);
        *(void **)(o + 0x1a0c) = NULL;
    }
    func_020d5174(o, 0, 0x1c50);
}

#pragma thumb reset
