// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_0200bc24_Obj {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    virtual void f13();
    virtual void f14();
    virtual void f15();
    virtual void f16();
    virtual void f17();
    virtual void f18();
    virtual void f19();
    virtual void Show();
    virtual void Hide();
    u8 unk4[0xca];
    u8 visible : 1;
};

struct UnkStruct_0200bc24 {
    u8 unk0[8];
    u32 time;
    u8 unkC[8];
    char buf[8];
    UnkStruct_0200bc24_Obj *obj;
    u8 active;
};

struct UnkStruct_0200bc24_Glob {
    u8 unk0[0x77c];
    s32 mode;
    u8 unk780[0xc];
    volatile u8 unk78C;
};

extern "C" {
extern UnkStruct_0200bc24_Glob *data_027e006c;
extern char data_02103998[];
u32 func_02031f90(UnkStruct_0200bc24_Glob *g);
u32 func_02030334(UnkStruct_0200bc24_Glob *g);
void func_020d683c(char *dst, u32 n, const char *fmt, ...);
}

static inline BOOL CanShow_0200bc24(UnkStruct_0200bc24_Glob *g) {
    if (g->unk78C != 0) {
        return FALSE;
    }
    return TRUE;
}

static inline BOOL IsActive_0200bc24(UnkStruct_0200bc24_Glob *g, u32 t, u32 en) {
    BOOL ok = CanShow_0200bc24(g);
    return (g->mode == 2 && t != 0 && en != 0 && ok) ? TRUE : FALSE;
}

extern "C" void func_0200bc24(UnkStruct_0200bc24 *s) {
    u32 t = func_02031f90(data_027e006c);
    u32 en = func_02030334(data_027e006c);
    u32 vis = s->obj->visible;
    BOOL ok;
    UnkStruct_0200bc24_Glob *g;
    if (t > 0xea24) {
        t = 0xea24;
    }
    if (s->time != t) {
        s->time = t;
        func_020d683c(s->buf, 8, data_02103998, (t + 0x3b) / 0x3c);
    }
    g = data_027e006c;
    if (g->unk78C == 0) {
        ok = TRUE;
    } else {
        ok = FALSE;
    }
    s->active = (g->mode == 2 && t != 0 && en != 0 && ok) ? TRUE : FALSE;
    if ((vis && !s->active) || (!vis && s->active)) {
        if (s->active) {
            s->obj->Show();
        } else {
            s->obj->Hide();
        }
    }
}

#pragma thumb reset
