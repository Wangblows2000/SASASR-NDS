// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct Anim_02018134 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5();
    virtual void SetFrame(u32 f);
};

struct State_021149f8 {
    u8 f0;
    u8 active;
    u8 pad2[0xc - 2];
    u32 startFrame;
    void *f10;
};

struct Screen_02018134 {
    u8 pad0[0x13];
    u8 f13;
};

extern "C" {

extern State_021149f8 data_021149f8;
extern Screen_02018134 *data_021151c4;
extern u8 *data_027e0188;
extern Anim_02018134 *data_02114a0c[];
extern void *data_02114604;

void func_0203eb7c(void);
void func_0203d2ec(void *p);
void func_0200e290(void);
void func_0203eba0(void);
void func_02018134(void);

}

static inline u32 GetPlane_A(void)
{
    return (*(vu32 *)0x04000000 & 0x1f00) >> 8;
}

static inline void SetPlane_A(u32 p)
{
    *(vu32 *)0x04000000 = (*(vu32 *)0x04000000 & ~0x1f00) | (p << 8);
}

static inline u32 GetPlane_B(void)
{
    return (*(vu32 *)0x04001000 & 0x1f00) >> 8;
}

static inline void SetPlane_B(u32 p)
{
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x1f00) | (p << 8);
}

#pragma thumb on

void func_02018134(void)
{
    if (data_021149f8.active) {
        u32 n;
        s32 i;
        SetPlane_A(GetPlane_A() | 0x10);
        SetPlane_B(GetPlane_B() | 0x18);
        if (data_021151c4 != 0) {
            data_021151c4->f13 = 1;
        }
        if (data_027e0188 != 0) {
            data_027e0188[0x2017] = 0;
        }
        n = (*(u32 *)0x02fffc3c - data_021149f8.startFrame) / 5;
        for (i = 0; i < 6; i++) {
            u32 f = n % 6;
            if (f >= 4) {
                f = 3;
            }
            data_02114a0c[i]->SetFrame(f);
            n++;
        }
        func_0203eb7c();
        func_0203d2ec(data_021149f8.f10);
        for (i = 0; i < 6; i++) {
            func_0203d2ec(data_02114a0c[i]);
        }
        if (data_02114604 != 0) {
            func_0200e290();
        }
        func_0203eba0();
    } else {
        SetPlane_B(GetPlane_B() & ~8);
        if (data_021151c4 != 0) {
            data_021151c4->f13 = 0;
        }
    }
}

#pragma thumb reset
