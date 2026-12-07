#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02005620 {
    u8 unk0[0xc];
    union {
        void *ptr;
        u8 flag;
    } unkC;
} UnkStruct_02005620;

extern u8 data_021145c8[];
void func_020382b0(u32 heap, void *p);

void func_02005620(UnkStruct_02005620 *self) {
    if (data_021145c8[1]) {
        if (self->unkC.ptr != NULL) {
            func_020382b0(2, self->unkC.ptr);
            self->unkC.ptr = NULL;
        }
    } else if (self->unkC.flag) {
        self->unkC.flag = 0;
    }
}

#pragma thumb reset
