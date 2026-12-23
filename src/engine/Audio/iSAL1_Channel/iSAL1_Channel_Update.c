// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_02058b10 {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v0a(); virtual void v0b();
    virtual void v0c(); virtual void v0d(); virtual void v0e(); virtual void v0f();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v1a(); virtual void v1b();
    virtual void v1c(); virtual void v1d();
    virtual void v1e();      /* 0x78 */
    virtual BOOL v1f();      /* 0x7c */
    virtual BOOL v20();      /* 0x80 */
    u8 pad4[0x78];
    s32 state;    /* 0x7c */
    s32 sub;      /* 0x80 */
};

extern "C" {
void iSAL1_PlaybackItem_UpdateFromGroups(UnkObj_02058b10 *o);

s32 iSAL1_Channel_Update(UnkObj_02058b10 *o) {
    BOOL a;
    BOOL b;
    switch (o->state) {
    case 0:
    case 1:
    case 2:
        return 0;
    }
    iSAL1_PlaybackItem_UpdateFromGroups(o);
    o->v1e();
    a = o->v1f();
    b = o->v20();
    if (a) {
        if (b) {
            switch (o->sub) {
            case 1:
            case 6:
                o->sub = 2;
                o->state = 4;
                break;
            case 0:
            case 2:
            case 3:
            case 5:
                break;
            case 4:
                o->sub = 5;
                o->state = 6;
                break;
            }
        } else {
            switch (o->sub) {
            case 1:
            case 6:
                o->sub = 2;
                o->state = 4;
                break;
            case 0:
            case 2:
            case 3:
            case 4:
            case 5:
                break;
            }
        }
    } else {
        if (b) {
            switch (o->sub) {
            case 4:
                o->sub = 5;
                o->state = 6;
                break;
            case 0:
            case 1:
            case 2:
            case 3:
            case 5:
            case 6:
                break;
            }
        } else {
            switch (o->sub) {
            case 2:
            case 3:
                o->sub = 0;
                o->state = 2;
                break;
            case 1:
                o->sub = 2;
                break;
            case 0:
            case 4:
            case 5:
            case 6:
                break;
            }
        }
    }
    return 0;
}
}

#pragma thumb reset
