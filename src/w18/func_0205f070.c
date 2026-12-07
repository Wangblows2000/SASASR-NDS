#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8148];
    u32 f8148;
    void *f814c;
    u32 f8150;
} UnkStruct_0205f070;

void func_0205e194(void *p);

void func_0205f070(UnkStruct_0205f070 *p) {
    switch (p->f8148) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        func_0205e194(p->f814c);
        p->f8148 = 0;
        p->f8150 = 0;
        break;
    }
}

#pragma thumb reset
