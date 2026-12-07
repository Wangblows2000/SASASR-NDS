#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
} UnkHeap_02043694;

u32 func_020d83fc(void);
void func_020d8410(u32 s);
void func_020c0784(void *h, s32 tag);
void *func_020c0738(void *h, u32 size, s32 align);

void *func_02043694(UnkHeap_02043694 *heap, u32 size, s32 align, s32 tag)
{
    u32 s = func_020d83fc();
    void *p;
    func_020c0784(heap->f4, tag);
    p = func_020c0738(heap->f4, size, align);
    func_020d8410(s);
    return p;
}

#pragma thumb reset
