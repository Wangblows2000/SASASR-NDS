// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Item_02006868 {
    virtual void v0();
    virtual void v1();
    virtual void *GetData();
    virtual s32 GetSize();
    virtual void v4();
    virtual void OnSaved();
};

struct Obj_02006868 {
    s32 f0;
    u16 f4;
    s32 f8;
    u8 fc[0x20c - 0xc];
    u8 f20c;
    u8 f20d;
    u8 f20e;
    u8 f20f;
    u8 f210[0x10];
    Item_02006868 *items[0x20];
    s32 addr[0x20];
    u32 count;
    u8 pad324[0x338 - 0x324];
    Item_02006868 *cur;
    s32 f33c;
    u32 *buf;
    u8 f344;
    s32 f348;
};

extern "C" {

extern u8 data_02114f5d;

s32 func_020d7dd8(void);
void func_02037fe0(s32);
void func_02037ff8(void);
u32 *func_0203803c(s32, s32);
s32 func_020d83fc(void);
void func_020d8410(s32);
void func_020d5208(const void *, void *, u32);
u32 func_020d0c24(void *, void *, s32);
BOOL func_0200626c(Obj_02006868 *, void *, s32, s32);
BOOL func_02006150(Obj_02006868 *, void *, s32, s32);
BOOL func_02006868(Obj_02006868 *o, u32 idx);

}

#pragma thumb on

static inline BOOL Sync_02006868(Obj_02006868 *o)
{
    u32 buf;

    if (*(volatile u8 *)&o->f20c == 0 || *(volatile u8 *)&o->f20d != 0) {
        return FALSE;
    }
    if (!func_0200626c(o, &buf, 0, 4)) {
        return FALSE;
    }
    while (*(volatile u8 *)&o->f20d != 0) {
    }
    return TRUE;
}

BOOL func_02006868(Obj_02006868 *o, u32 idx)
{
    u32 i;
    s32 intr;
    void *data;

    if (o->f20c == 0 || o->f20d != 0) {
        return FALSE;
    }
    if (!Sync_02006868(o)) {
        return FALSE;
    }
    if (idx == 0 || idx > o->count) {
        return FALSE;
    }
    i = idx - 1;
    o->cur = o->items[i];
    data_02114f5d = 1;
    func_02037fe0(1);
    o->buf = func_0203803c(3, o->cur->GetSize() + 4);
    func_02037ff8();
    data_02114f5d = 0;
    intr = func_020d83fc();
    data = o->cur->GetData();
    func_020d5208(data, o->buf + 1, o->cur->GetSize());
    o->cur->OnSaved();
    func_020d8410(intr);
    *o->buf = func_020d0c24(o->fc, o->buf + 1, o->cur->GetSize());
    o->f348 = func_020d7dd8();
    return func_02006150(o, o->buf, o->addr[i], o->cur->GetSize() + 4);
}

#pragma thumb reset
