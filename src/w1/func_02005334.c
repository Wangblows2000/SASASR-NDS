#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02005334 {
    u32 unk0;
    void *unk4;
    u32 unk8;
    union {
        void *ptr;
        u8 flag;
    } unkC;
} UnkStruct_02005334;

extern u8 data_021145c8[];
void func_020382b0(u32 heap, void *p);
void func_02038350(void *p);

UnkStruct_02005334 *func_02005334(UnkStruct_02005334 *self) {
    if (data_021145c8[1]) {
        if (self->unkC.ptr != NULL) {
            func_020382b0(2, self->unkC.ptr);
            self->unkC.ptr = NULL;
        }
    } else if (self->unkC.flag) {
        self->unkC.flag = 0;
    }
    if (self->unk4 != NULL) {
        func_02038350(self->unk4);
    }
    self->unk4 = NULL;
    self->unk8 = 0;
    return self;
}

#pragma thumb reset
