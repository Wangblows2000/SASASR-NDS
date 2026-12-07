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
extern u8 data_02114f5d;
void func_02037fe0(u32 heap);
void func_02037ff8(void);
void *func_0203803c(u32 heap, u32 size);
u32 func_020d7dd8(void);
BOOL func_0200626c(UnkStruct_02006724 *s, void *buf, u32 id, u32 size);
}

extern "C" BOOL func_02006724(UnkStruct_02006724 *s, u32 n) {
    if (s->ready == 0 || s->pending != 0) {
        return FALSE;
    }
    if (n == 0 || n > s->count) {
        return FALSE;
    }
    n--;
    s->unk20F = 0;
    s->src = (UnkStruct_02006724_Src *)s->sizes[n];
    data_02114f5d = 1;
    func_02037fe0(1);
    s->buf = func_0203803c(3, s->src->GetSize() + 4);
    func_02037ff8();
    data_02114f5d = 0;
    s->unk348 = func_020d7dd8();
    return func_0200626c(s, s->buf, s->ids[n], s->src->GetSize() + 4);
}

#pragma thumb reset
