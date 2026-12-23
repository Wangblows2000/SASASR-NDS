// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkStruct_0205a4b4 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d(); virtual void v1e(); virtual s32 v1f();
    u8 pad4[0x7c - 4];
    s32 f7c;
};

extern "C" {

s32 iSAL1_Channel_Update(UnkStruct_0205a4b4 *p);

s32 iSAL1_Channel_DS_Update(UnkStruct_0205a4b4 *p) {
    s32 r = iSAL1_Channel_Update(p);
    if (r != 0) {
        return r;
    }
    r = p->v1f();
    if (p->f7c == 3) {
        if (r == 1) {
            p->f7c = 4;
        }
    } else if (r == 0) {
        switch (p->f7c) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 6:
            break;
        case 4:
        case 5:
            p->f7c = 2;
            break;
        }
    }
    return 0;
}

}

#pragma thumb reset
