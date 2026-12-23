// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205eaa8 {
    virtual void v0();
};

struct UnkSub_0205eaa8 {
    u32 f0;
    UnkObj_0205eaa8 *f4;
    u8 pad8[0x10 - 8];
    u32 f10;
    u8 pad14[0x48 - 0x14];
    u32 f48;
    u8 f4c[4];
};

struct UnkStruct_0205eaa8 {
    void *vtbl;
    u8 pad4[0xc - 4];
    UnkSub_0205eaa8 sub;
};

extern "C" {

extern u8 AudioManager_vtable[];

void FileReader_dtor(void *p);
void _ZdlPv(void *p);

UnkStruct_0205eaa8 *AudioManager_deletingDtor(UnkStruct_0205eaa8 *p) {
    UnkSub_0205eaa8 *q;
    p->vtbl = AudioManager_vtable;
    q = &p->sub;
    q->f4->v0();
    q->f4 = 0;
    if (q->f10 != 0) {
        q->f10 = 0;
    }
    q->f48 = 0;
    FileReader_dtor(q->f4c);
    _ZdlPv(p);
    return p;
}

}

#pragma thumb reset
