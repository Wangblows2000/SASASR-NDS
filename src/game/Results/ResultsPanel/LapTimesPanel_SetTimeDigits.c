// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_0200d814_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6(u32 a);
};

extern "C" {
extern char data_02103c60[];
void OS_SPrintf(char *dst, const char *fmt, ...);
void Sprite_SetCell(UnkStruct_0200d814_Obj *obj, s32 n);
}

extern "C" void LapTimesPanel_SetTimeDigits(void *self, u32 t, UnkStruct_0200d814_Obj **digits) {
    char buf[0xc];
    s32 vals[8];
    s32 i;

    if (t == (u32)-1) {
        t = 0;
    }
    if (t > 0x57030) {
        t = 0x57030;
    }
    OS_SPrintf(buf, data_02103c60, t / 3600, (t % 3600) / 60, ((t % 60) * 100) / 6);
    for (i = 7; i >= 0; i--) {
        if (buf[i] == ':') {
            vals[i] = 11;
        } else {
            vals[i] = buf[i] - '0';
        }
    }
    for (i = 0; i < 8; i++) {
        Sprite_SetCell(digits[i], vals[i]);
        digits[i]->f6(0);
    }
}

#pragma thumb reset
