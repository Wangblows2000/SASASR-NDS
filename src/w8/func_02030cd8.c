// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02030cd8 {
    virtual void v0(); virtual void v1();
};

struct UnkStruct_02030cd8 {
    u8 pad0[4];
    UnkObj_02030cd8 *f4;
    u8 pad8[0x48 - 8];
    void *f48;
    UnkObj_02030cd8 *f4c;
    void *f50;
    void *f54;
    UnkObj_02030cd8 *f58;
    void *f5c;
    UnkObj_02030cd8 *f60;
};

extern "C" {

extern UnkObj_02030cd8 *data_02114ec4;
extern void *data_027e0060;

void func_0200f29c(void *);
void func_0203c5dc(void);
void func_0200f9f8(void);
void func_02008320(void *);
void func_02008e74(void *);
void func_0200c684(void *);
void func_0200ff8c(void *);
void func_02038344(void *);

void func_02030cd8(UnkStruct_02030cd8 *o)
{
    void *p;
    if (data_02114ec4 != NULL) {
        data_02114ec4->v1();
    }
    data_02114ec4 = 0;
    if (o->f4 != NULL) {
        o->f4->v1();
    }
    func_0200f29c(data_027e0060);
    func_0203c5dc();
    func_0200f9f8();
    p = o->f50;
    if (p != NULL) {
        func_02008320(p);
        func_02038344(p);
    }
    p = o->f54;
    if (p != NULL) {
        func_02008e74(p);
        func_02038344(p);
    }
    p = o->f5c;
    if (p != NULL) {
        func_0200c684(p);
        func_02038344(p);
    }
    if (o->f58 != NULL) {
        o->f58->v1();
    }
    if (o->f4c != NULL) {
        o->f4c->v1();
    }
    if (o->f60 != NULL) {
        o->f60->v1();
    }
    p = o->f48;
    if (p != NULL) {
        func_0200ff8c(p);
        func_02038344(p);
    }
}

}

#pragma thumb reset
