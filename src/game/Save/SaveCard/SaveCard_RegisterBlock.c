// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkStruct_02006384_Obj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual u32 GetSize();
};

typedef struct UnkStruct_02006384 {
    u8 unk0[0x220];
    UnkStruct_02006384_Obj *objs[32];
    u32 offsets[32];
    u32 count;
    u32 unk324[3];
    u32 unk330;
    u32 pos;
} UnkStruct_02006384;

extern "C" u32 SaveCard_RegisterBlock(UnkStruct_02006384 *self, UnkStruct_02006384_Obj *obj);

#pragma thumb on

extern "C" u32 SaveCard_RegisterBlock(UnkStruct_02006384 *self, UnkStruct_02006384_Obj *obj) {
    if (self->count < 0x20) {
        self->objs[self->count] = obj;
        self->offsets[self->count] = self->pos;
        self->pos += 4;
        self->pos += obj->GetSize();
        self->count++;
        if (self->unk330 < 3) {
            self->unk324[self->unk330] = self->pos;
            self->pos += 0x10;
            self->unk330++;
        }
        return self->count;
    }
    return 0;
}

#pragma thumb reset
