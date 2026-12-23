// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Entities/JumpTarget.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/Entity.h"

extern "C" void _ZdlPv(void *p);

struct UnkObj_02017b7c {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void v14(s32 a);
};

#pragma thumb on

BOOL JumpTarget_Init(UnkObj_02017b7c *o)
{
    Entity_Init((Entity *)o);
    o->v14(0);
    return TRUE;
}

void JumpTarget_Update(void) {
}

void JumpTarget_GetTypeHash(NameHash *out) {
    if (!(sJumpTargetTypeHashGuard & 1)) {
        sJumpTargetTypeHash.hash = NameHash_FromString(&sJumpTargetTypeHash, (const s8 *)data_02104398);
        sJumpTargetTypeHashGuard |= 1;
    }
    *out = sJumpTargetTypeHash;
}

s32 JumpTarget_dtor(s32 p0) {
    ((s32 (*)(...))Entity_dtorBase)();
    return (s32)p0;
}

s32 JumpTarget_deletingDtor(s32 p0) {
    ((s32 (*)(...))Entity_dtorBase)();
    _ZdlPv((void *)p0);
    return (s32)p0;
}

#pragma thumb reset

