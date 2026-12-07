// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_0203b170_Obj {
    virtual void f0();
    virtual void f1();
};

struct UnkStruct_0203b170_Mgr {
    u8 unk0[0x8];
    void *unk8;
    u8 unkC[0x8];
    void *unk14;
};

struct UnkStruct_0203b170 {
    UnkStruct_0203b170_Obj *obj;
    u8 unk4[0x4];
    u32 unk8;
    u8 unkC[0xc];
    u32 unk18;
    u8 unk1c;
};

extern "C" {
extern u8 data_02118c0c[];
extern u8 data_02118c80[];
extern u8 data_02115164[];
extern UnkStruct_0203b170_Mgr *data_02118474;
extern void *data_027e0098;
void func_02064a74(void *p, u32 hash);
void func_02065740(void *p, void *q);
void func_0203830c(void);
void func_02060d14(void);
void func_02038350(void *p);
void func_02038344(void *p);
void func_0203800c(s32 id);
void func_02038c74(void *p);
}

extern "C" void func_0203b170(UnkStruct_0203b170 *self) {
    self->unk1c = 0;
    func_02064a74(data_02118c0c, 0x39a9538d);
    func_02064a74(data_02118c0c, 0x887d7512);
    func_02064a74(data_02118c0c, 0xdf93125b);
    func_02065740(data_02118c80, &self->unk18);
    func_02065740(data_02118c80, data_02115164);
    func_0203830c();
    if (self->obj != 0) self->obj->f1();
    self->unk8 = 0;
    func_02060d14();
    if (data_02118474 != 0) {
        UnkStruct_0203b170_Mgr *m = data_02118474;
        if (m != 0) {
            func_02038350(m->unk14);
            m->unk14 = 0;
            func_02038350(m->unk8);
            m->unk8 = 0;
            func_02038344(m);
        }
        data_02118474 = 0;
    }
    func_0203800c(2);
    func_02038c74(data_027e0098);
}

#pragma thumb reset
