#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_02005620 {
    u8 unk0[0xc];
    union {
        void *ptr;
        u8 flag;
    } unkC;
} UnkStruct_02005620;

extern u8 sFileSystem[];
void Heap_FreeTemp(u32 heap, void *p);

void FileReader_Close(UnkStruct_02005620 *self) {
    if (sFileSystem[1]) {
        if (self->unkC.ptr != NULL) {
            Heap_FreeTemp(2, self->unkC.ptr);
            self->unkC.ptr = NULL;
        }
    } else if (self->unkC.flag) {
        self->unkC.flag = 0;
    }
}

#pragma thumb reset
