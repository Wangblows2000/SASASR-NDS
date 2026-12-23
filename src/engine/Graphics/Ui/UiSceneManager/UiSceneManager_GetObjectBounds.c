// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w20/obj.h>

#pragma thumb on
#include <w20/scene.h>

struct UnkVec_02064de0 {
    s32 x;
    s32 y;
};

struct UnkInfo_02064de0 {
    UnkVec_02064de0 a;
    UnkVec_02064de0 b;
    UnkVec_02064de0 c;
    UnkVec_02064de0 d;
    u8 e;
    u8 pad21;
    u16 f;
};

struct UnkType_02064de0 {
    u32 f0;
    u32 type;
};

struct UnkObj_02064de0 {
    W20_VTABLE
    u8 pad4[0xcc];
    UnkType_02064de0 *fd0;
    u8 padd4[0x24];
    UnkInfo_02064de0 info;
};


extern "C" BOOL UiSceneManager_GetObjectBounds(void *p, u32 key, UnkInfo_02064de0 *out) {
    UnkObj_02064de0 *o = (UnkObj_02064de0 *)UiObjectRegistry_Find(&gUiObjects, key);
    if (o != 0) {
        u32 type = o->fd0->type;
        if (type == 0x4247534d || type == 0x54524150) {
            return FALSE;
        }
        o->v46(&o->info);
        {
            s32 x = o->info.a.x;
            s32 y = o->info.a.y;
            out->a.y = y;
            out->a.x = x;
        }
        {
            s32 x = o->info.b.x;
            s32 y = o->info.b.y;
            out->b.y = y;
            out->b.x = x;
        }
        {
            s32 x = o->info.c.x;
            s32 y = o->info.c.y;
            out->c.y = y;
            out->c.x = x;
        }
        {
            s32 x = o->info.d.x;
            s32 y = o->info.d.y;
            out->d.y = y;
            out->d.x = x;
        }
        out->e = o->info.e;
        out->f = o->info.f;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
