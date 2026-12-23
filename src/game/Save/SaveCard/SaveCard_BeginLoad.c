// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_02006724_Src {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual u32 GetSize();
};

struct UnkStruct_02006724 {
    u8 unk0[0x20c];
    u8 ready;
    volatile u8 pending;
    u8 error;
    u8 unk20F;
    u8 unk210[0x10];
    u32 sizes[32];
    u32 ids[32];
    u32 count;
    u8 unk324[0x18];
    UnkStruct_02006724_Src *src;
    void *buf;
    u32 unk344;
    u32 unk348;
};

extern "C" {
extern u8 gHeapUseTemp;
void Heap_Push(u32 heap);
void Heap_Pop(void);
void *Heap_Alloc(u32 heap, u32 size);
u32 OS_GetTick(void);
BOOL SaveCard_ReadAsync(UnkStruct_02006724 *s, void *buf, u32 id, u32 size);
}

extern "C" BOOL SaveCard_BeginLoad(UnkStruct_02006724 *s, u32 n) {
    if (s->ready == 0 || s->pending != 0) {
        return FALSE;
    }
    if (n == 0 || n > s->count) {
        return FALSE;
    }
    n--;
    s->unk20F = 0;
    s->src = (UnkStruct_02006724_Src *)s->sizes[n];
    gHeapUseTemp = 1;
    Heap_Push(1);
    s->buf = Heap_Alloc(3, s->src->GetSize() + 4);
    Heap_Pop();
    gHeapUseTemp = 0;
    s->unk348 = OS_GetTick();
    return SaveCard_ReadAsync(s, s->buf, s->ids[n], s->src->GetSize() + 4);
}

#pragma thumb reset
