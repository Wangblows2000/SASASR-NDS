// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Item_02006620 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual s32 GetSize();
};

struct Obj_02006620 {
    s32 f0;
    u16 f4;
    s32 f8;
    u8 fc[0x20c - 0xc];
    u8 f20c;
    u8 f20d;
    u8 f20e;
    u8 f20f;
    u8 f210[0x10];
    Item_02006620 *items[0x20];
    s32 addr[0x20];
    u32 count;
};

extern "C" {

extern u8 sSaveCardForceError;
extern u8 gHeapUseTemp;

void OS_GetTick(void);
void Heap_Push(s32);
void Heap_Pop(void);
u32 *Heap_Alloc(s32, s32);
void Heap_Free(s32, void *);
u32 MATH_CalcCRC16(void *, void *, s32);
BOOL SaveCard_ReadAsync(Obj_02006620 *, void *, s32, s32);
BOOL SaveCard_VerifyBlock(Obj_02006620 *o, u32 idx);

}

#pragma thumb on

static inline BOOL Check_02006620(Obj_02006620 *o)
{
    if (sSaveCardForceError) {
        return TRUE;
    }
    return o->f20e;
}

BOOL SaveCard_VerifyBlock(Obj_02006620 *o, u32 idx)
{
    BOOL err;
    u32 *buf;
    u32 crc;
    u32 i;

    if (o->f20c == 0 || o->f20d != 0) {
        return FALSE;
    }
    if (idx == 0 || idx > o->count) {
        return FALSE;
    }
    err = FALSE;
    i = idx - 1;
    OS_GetTick();
    gHeapUseTemp = 1;
    Heap_Push(1);
    buf = Heap_Alloc(3, o->items[i]->GetSize() + 4);
    Heap_Pop();
    gHeapUseTemp = 0;
    if (!SaveCard_ReadAsync(o, buf, o->addr[i], o->items[i]->GetSize() + 4)) {
        err = TRUE;
    }
    while (*(volatile u8 *)&o->f20d != 0) {
    }
    if (Check_02006620(o)) {
        err = TRUE;
    }
    crc = *buf;
    if (crc != MATH_CalcCRC16(o->fc, buf + 1, o->items[i]->GetSize())) {
        err = TRUE;
    }
    gHeapUseTemp = 1;
    Heap_Free(3, buf);
    gHeapUseTemp = 0;
    OS_GetTick();
    return err;
}

#pragma thumb reset
