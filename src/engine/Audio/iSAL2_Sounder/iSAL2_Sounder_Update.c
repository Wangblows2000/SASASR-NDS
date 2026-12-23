// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w18/vobj.h"

#pragma thumb on

struct UnkObj_0205bf3c {
    W18_VTABLE
};

struct UnkStruct_0205bf3c {
    W18_VTABLE
    u8 pad4[0x68 - 4];
    void *f68;
    u8 pad6c[0x7c - 0x6c];
    s32 f7c;
    u8 pad80[0xcc - 0x80];
    UnkObj_0205bf3c *fcc;
    UnkObj_0205bf3c *fd0;
    s32 fd4;
    u8 fd8;
};

extern "C" {

extern char data_0210a1f4[];

void iSAL2_Noise_Update(UnkStruct_0205bf3c *p);
s32 iSAL1_Channel_GetState(UnkObj_0205bf3c *o);
s32 iSAL1_Streamer_GetState(UnkObj_0205bf3c *o);
s32 iSAL1_AudioManager_ReleaseStreamer(void *mgr, UnkObj_0205bf3c *o);
void Debug_Printf(const char *fmt, ...);

static inline s32 Release_0205bf3c(UnkStruct_0205bf3c *p) {
    s32 e;
    if (p->fd0 == NULL) {
        return 1;
    }
    e = p->fd0->v32();
    if (e != 0) {
        if (e == 0x16) {
            return 0x16;
        }
        return 1;
    }
    e = iSAL1_AudioManager_ReleaseStreamer(p->f68, p->fd0);
    if (e != 0) {
        if (e == 0x14) {
            return 0x13;
        }
        return 1;
    }
    p->fd0 = 0;
    p->fd4 = 0;
    return 0;
}

s32 iSAL2_Sounder_Update(UnkStruct_0205bf3c *p) {
    if (p->fcc != NULL || p->fd0 != NULL) {
        iSAL2_Noise_Update(p);
    }
    if (p->fcc != NULL && p->f7c == 1) {
        switch (iSAL1_Channel_GetState(p->fcc)) {
        case 0:
        case 1:
        case 2:
            if (p->v16()) {
                return 1;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 6:
            break;
        }
    }
    if (p->fd0 != NULL) {
        if (p->fd8 == 1) {
            if (Release_0205bf3c(p) == 0) {
                Debug_Printf(data_0210a1f4);
                p->fd8 = 0;
            }
        } else if (p->f7c == 1) {
            switch (iSAL1_Streamer_GetState(p->fd0)) {
            case 0:
            case 1:
            case 2:
                if (p->v16()) {
                    return 1;
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                break;
            }
        }
    }
    return 0;
}

}

#pragma thumb reset
