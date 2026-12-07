// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkSnd_02030e4c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(s32);
};

struct UnkMgr_02030e4c {
    u8 pad0[0x4c];
    void *f4c;
};

struct UnkStruct_02030e4c {
    u8 pad0[0x4c];
    void *f4c;
    u8 pad50[0x78c - 0x50];
    u8 f78c;
    u8 f78d;
    u8 f78e;
    u8 f78f;
};

extern "C" {

extern u8 *data_027e0188;
extern u8 *data_027e0060;
extern UnkMgr_02030e4c *data_027e006c;
extern void *data_02118ba8;

void func_0200733c(void *, BOOL);
void func_02007960(void *, s32);
void func_020078fc(void *, s32);
void func_0205ee58(void *);
void func_0205ef24(void *);
UnkSnd_02030e4c *func_0205e478(void);

void func_02030e4c(UnkStruct_02030e4c *o, u8 v)
{
    o->f78c = v;
    o->f78f = v;
    data_027e0188[0x209c] = o->f78c;
    data_027e0060[0x64c] = o->f78c;
    func_0200733c(o->f4c, o->f78c == 0);
    if (o->f78c != 0) {
        func_02007960(data_027e006c->f4c, 0);
        func_0205ee58(data_02118ba8);
        func_0205e478()->v26(0x23);
    } else {
        func_020078fc(data_027e006c->f4c, 0);
        func_0205ef24(data_02118ba8);
        func_0205e478()->v26(0x46);
    }
}

}

#pragma thumb reset
