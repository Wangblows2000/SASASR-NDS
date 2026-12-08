#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xe4];
    u16 fe4;
} UnkStruct_0212038c;

extern UnkStruct_0212038c *data_0212038c;
extern void func_020c959c(u16 v);
extern void func_020c95e4(u16 v);

s32 func_0208c458(void *p, s32 event) {
    switch (event) {
    case 9:
        func_020c959c(data_0212038c->fe4);
        return 0;
    case 10:
        func_020c95e4(data_0212038c->fe4);
        return 0;
    case 1:
        return 4;
    }
    return 0x102;
}

#pragma thumb reset
