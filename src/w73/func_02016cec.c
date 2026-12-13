// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Scene_02016cec {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual void Set(s32 a);
};

struct Screen_02016cec {
    virtual void v0();
    virtual void v1();
    virtual void Fade(s32 a, s32 b);
    u8 pad4[0x12 - 4];
    u8 f12;
};

struct Net_02016cec {
    u8 pad0[0x28];
    void *f28;
};

struct G_02016cec {
    u8 pad0[0x648];
    u32 f648;
    u8 f64c;
};

extern "C" {

extern void *data_02118ba8;
extern void *data_0211847c;
extern void *data_02118478;
extern void *data_02115168;
extern void *data_027e0098;
extern Net_02016cec *data_027e018c;
extern void *data_027e006c;
extern void *data_027e0188;
extern Screen_02016cec *data_021151c4;
extern G_02016cec *data_027e0060;
extern void *data_021145c4;

Scene_02016cec *func_0205e478(void);
void func_0205eb8c(void *p, s32 a);
void func_0205ee54(void *p);
void func_0205ed90(void *p);
void func_0204ae44(void *p);
void func_02038344(void *p);
void func_0204a2fc(void *p);
void func_0203b2f4(void *p);
void func_0203b170(void *p);
void func_02038c74(void *p);
void func_020435c4(void *p, s32 a);
void func_02030cd8(void *p);
void func_02039b00(void *p, s32 a);
void func_02039b7c(void *p, void *q, s32 a);
void func_02016ba8(void);
void func_02005254(void *p);
void func_0203c2bc(void *p, u32 c, u32 n);
void func_02016cec(u32 mode);

}

#pragma thumb on

void func_02016cec(u32 mode)
{
    void *p;

    switch (mode) {
    case 0:
    case 1:
        break;
    case 2:
        func_0205e478()->Set(0);
        func_0205eb8c(data_02118ba8, 0);
        func_0205ee54(data_02118ba8);
        func_0204ae44(data_0211847c);
        func_02038344(data_0211847c);
        data_0211847c = 0;
        p = data_02118478;
        if (p != 0) {
            func_0204a2fc(p);
            func_02038344(p);
        }
        data_02118478 = 0;
        func_0203b2f4(data_02115168);
        func_0203b170(data_02115168);
        func_02038c74(data_027e0098);
        func_0205ed90(data_02118ba8);
        break;
    case 3:
        if (data_027e018c->f28 != 0) {
            func_020435c4(data_027e018c->f28, 1);
        }
        func_0205eb8c(data_02118ba8, 0);
        func_0205ed90(data_02118ba8);
        func_02030cd8(data_027e006c);
        func_02039b00(data_027e0188, 0);
        func_02039b7c(data_027e0188, data_021151c4, 3);
        {
            G_02016cec *g = data_027e0060;
            g->f64c = 0;
            g->f648 = 0;
        }
        func_02016ba8();
        func_02005254(data_021145c4);
        data_021151c4->f12 = 1;
        func_0203c2bc(data_021151c4, 0x7fff, 0x1f);
        data_021151c4->Fade(1, 0);
        func_0205ee54(data_02118ba8);
        func_0205eb8c(data_02118ba8, 0);
        func_02038c74(data_027e0098);
        break;
    }
}

#pragma thumb reset
