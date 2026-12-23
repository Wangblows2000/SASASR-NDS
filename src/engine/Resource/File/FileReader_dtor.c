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

extern u8 sFileSystem[];
void Heap_FreeTemp(u32 heap, void *p);
void _ZdaPv(void *p);

UnkStruct_02005334 *FileReader_dtor(UnkStruct_02005334 *self) {
    if (sFileSystem[1]) {
        if (self->unkC.ptr != NULL) {
            Heap_FreeTemp(2, self->unkC.ptr);
            self->unkC.ptr = NULL;
        }
    } else if (self->unkC.flag) {
        self->unkC.flag = 0;
    }
    if (self->unk4 != NULL) {
        _ZdaPv(self->unk4);
    }
    self->unk4 = NULL;
    self->unk8 = 0;
    return self;
}

#pragma thumb reset
