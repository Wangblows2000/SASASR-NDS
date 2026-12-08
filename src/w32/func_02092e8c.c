#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0xb4];
    s32 unkB4;
} UnkStruct_02092e8c;

typedef struct {
    u8 pad[0x14];
    u8 unk14;
} UnkStruct_020996c0;

void func_020b09c8(UnkStruct_02092e8c *p);
UnkStruct_020996c0 *func_020996c0(void);

void func_02092e8c(UnkStruct_02092e8c *p) {
    if (p != NULL) {
        func_020b09c8(p);
        if (p->unkB4 == 0) {
            switch (func_020996c0()->unk14) {
            case 0:
            case 2:
            case 3:
                func_020996c0();
                break;
            }
        }
    }
}

#pragma thumb reset
