#include <nitro/types.h>

void *G2_GetBG2ScrPtr(void) {
    u32 mode = *(vu32 *)0x04000000 & 7;
    u32 cnt = *(vu16 *)0x0400000c;
    u32 off = ((*(vu32 *)0x04000000 & 0x38000000) >> 27) << 16;
    u32 base = (cnt & 0x1f00) >> 8;
    switch (mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        return (void *)(0x06000000 + off + (base << 11));
    case 5:
        if (cnt & 0x80) {
            return (void *)(0x06000000 + (base << 14));
        } else {
            return (void *)(0x06000000 + off + (base << 11));
        }
    case 6:
        return (void *)0x06000000;
    default:
        return NULL;
    }
}
