// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
struct UnkVar_0206ceb4 {
    s32 a;
    s32 type;
};
struct UnkReq_0206ceb4 {
    u32 f0;
    u8 f4;
    u32 f8;
    u32 fc;
    s32 n;
    UnkVar_0206ceb4 v;
};
struct UnkObj_0206ceb4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual s32 Call(UnkReq_0206ceb4 *req);
};
extern "C" UnkVar_0206ceb4 kScriptNil;
extern "C" void ScriptVariant_Assign(UnkVar_0206ceb4 *dst, UnkVar_0206ceb4 *src);
extern "C" void ScriptVariant_dtor(UnkVar_0206ceb4 *v);
#pragma thumb on
extern "C" BOOL ScriptArrayType_CreateArray(UnkObj_0206ceb4 *o, UnkVar_0206ceb4 *out, s32 n) {
    UnkReq_0206ceb4 req;
    req.v.a = 0;
    req.v.type = 0;
    req.f4 = 1;
    req.f0 = 0;
    req.f8 = 0;
    req.fc = 0;
    req.n = n;
    if (o->Call(&req) == 0) {
        ScriptVariant_Assign(out, &kScriptNil);
        ScriptVariant_dtor(&req.v);
        return FALSE;
    }
    ScriptVariant_Assign(out, &req.v);
    ScriptVariant_dtor(&req.v);
    return TRUE;
}
#pragma thumb reset
