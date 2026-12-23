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
extern "C" UnkHandler_0206a738 *ScriptTypeHandler_Find(u32 type);
extern "C" void ScriptVm_Print(UnkStr_0206a738 *out, const char *s);
extern "C" s32 OS_SPrintf(char *buf, const char *fmt, ...);
extern "C" double _f2d(u32 f);
extern char data_0210bf0c[];
extern char data_0210bf04[];
extern char data_0210bf08[];
extern char data_0210bf10[];
extern char data_0210bf18[];
#pragma thumb on
extern "C" void ScriptVm_PrintVariant(UnkStr_0206a738 *out, UnkVal_0206a738 *v) {
    switch (v->type) {
    case 1: {
        char buf[0x40];
        OS_SPrintf(buf, data_0210bf0c, _f2d(v->v));
        ScriptVm_Print(out, buf);
        return;
    }
    case 2: {
        char buf[0x40];
        OS_SPrintf(buf, data_0210bf04, v->v);
        ScriptVm_Print(out, buf);
        return;
    }
    case 3:
    case 4: {
        char buf[0x40];
        OS_SPrintf(buf, data_0210bf08, v->v);
        ScriptVm_Print(out, buf);
        return;
    }
    case 0:
        ScriptVm_Print(out, data_0210bf10);
        return;
    case 5:
    case 6:
        ScriptVm_Print(out, (const char *)v->v);
        return;
    default: {
        UnkHandler_0206a738 *h = ScriptTypeHandler_Find(*(volatile u32 *)&v->type);
        if (h != 0) {
            h->ToString(out, v->v);
            return;
        }
        ScriptVm_Print(out, data_0210bf18);
        return;
    }
    }
}
#pragma thumb reset
