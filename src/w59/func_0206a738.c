// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkStr_0206a738;
struct UnkVal_0206a738 {
    u32 v;
    u32 type;
};
struct UnkHandler_0206a738 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void ToString(UnkStr_0206a738 *out, u32 v);
};
extern "C" UnkHandler_0206a738 *func_02069ba4(u32 type);
extern "C" void func_0206ca10(UnkStr_0206a738 *out, const char *s);
extern "C" s32 func_020d680c(char *buf, const char *fmt, ...);
extern "C" double func_020e7c20(u32 f);
extern char data_0210bf0c[];
extern char data_0210bf04[];
extern char data_0210bf08[];
extern char data_0210bf10[];
extern char data_0210bf18[];
#pragma thumb on
extern "C" void func_0206a738(UnkStr_0206a738 *out, UnkVal_0206a738 *v) {
    switch (v->type) {
    case 1: {
        char buf[0x40];
        func_020d680c(buf, data_0210bf0c, func_020e7c20(v->v));
        func_0206ca10(out, buf);
        return;
    }
    case 2: {
        char buf[0x40];
        func_020d680c(buf, data_0210bf04, v->v);
        func_0206ca10(out, buf);
        return;
    }
    case 3:
    case 4: {
        char buf[0x40];
        func_020d680c(buf, data_0210bf08, v->v);
        func_0206ca10(out, buf);
        return;
    }
    case 0:
        func_0206ca10(out, data_0210bf10);
        return;
    case 5:
    case 6:
        func_0206ca10(out, (const char *)v->v);
        return;
    default: {
        UnkHandler_0206a738 *h = func_02069ba4(*(volatile u32 *)&v->type);
        if (h != 0) {
            h->ToString(out, v->v);
            return;
        }
        func_0206ca10(out, data_0210bf18);
        return;
    }
    }
}
#pragma thumb reset
