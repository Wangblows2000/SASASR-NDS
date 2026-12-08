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

extern u8 data_021145d0;
extern u8 data_02114f5d;

void func_020d7dd8(void);
void func_02037fe0(s32);
void func_02037ff8(void);
u32 *func_0203803c(s32, s32);
void func_020380d0(s32, void *);
u32 func_020d0c24(void *, void *, s32);
BOOL func_0200626c(Obj_02006620 *, void *, s32, s32);
BOOL func_02006620(Obj_02006620 *o, u32 idx);

}

#pragma thumb on

static inline BOOL Check_02006620(Obj_02006620 *o)
{
    if (data_021145d0) {
        return TRUE;
    }
    return o->f20e;
}

BOOL func_02006620(Obj_02006620 *o, u32 idx)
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
    func_020d7dd8();
    data_02114f5d = 1;
    func_02037fe0(1);
    buf = func_0203803c(3, o->items[i]->GetSize() + 4);
    func_02037ff8();
    data_02114f5d = 0;
    if (!func_0200626c(o, buf, o->addr[i], o->items[i]->GetSize() + 4)) {
        err = TRUE;
    }
    while (*(volatile u8 *)&o->f20d != 0) {
    }
    if (Check_02006620(o)) {
        err = TRUE;
    }
    crc = *buf;
    if (crc != func_020d0c24(o->fc, buf + 1, o->items[i]->GetSize())) {
        err = TRUE;
    }
    data_02114f5d = 1;
    func_020380d0(3, buf);
    data_02114f5d = 0;
    func_020d7dd8();
    return err;
}

#pragma thumb reset
