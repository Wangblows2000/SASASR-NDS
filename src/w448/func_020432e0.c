// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

extern "C" {
extern s32 data_02117834;
void func_020d6d2c(void *queue);
void func_020d6ec8(s32 ms);
BOOL func_020d7188(void *mq, void **msg, s32 flags);
void func_020436c4(void *heap, void *p);
}

struct UnkObj_020432e0 {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual BOOL v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24(void *msg);
    virtual void v28();

    u32 f4;
    void *f8;
    u8 padc[0x30d4 - 0xc];
    u8 mq[0x3178 - 0x30d4];
    u8 q[0x3189 - 0x3178];
    u8 b3189;
    u8 b318a;
};

#pragma thumb on
extern "C" void func_020432e0(UnkObj_020432e0 *o)
{
    void *msg;
    for (;;) {
        if (*(u8 *)((u8 *)o + 0x3189) && !*(u8 *)((u8 *)o + 0x318a))
            func_020d6d2c((u8 *)o + 0x3178);
        else
            func_020d6ec8(0x10);
        if (o->v0c())
            continue;
        o->v28();
        while (func_020d7188((u8 *)o + 0x30d4, &msg, 0)) {
            void *m = msg;
            o->v24(m);
            data_02117834--;
            func_020436c4(o->f8, m);
        }
    }
}
#pragma thumb reset
