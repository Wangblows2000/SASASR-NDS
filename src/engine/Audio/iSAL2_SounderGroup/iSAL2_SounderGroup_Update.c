// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w87/sndgrp.h>
#include <w18/vobj.h>

#pragma thumb on

struct UnkEnt_0205cd90 {
    u32 f0;
    u8 f4;
    u8 pad5[0x23];
    W87Voice *f28;
};

struct UnkNode_0205cd90 {
    UnkEnt_0205cd90 *data;
    UnkNode_0205cd90 *next;
};

struct UnkStruct_0205cd90 {
    W18_VTABLE
    u8 pad4[0x2c];
    s32 f30;
    u8 pad34[4];
    s8 f38;
    u8 pad39[7];
    W87Vec f40;
    W87Vec f4c;
    s32 f58;
    s32 f5c;
    s32 f60;
    u8 pad64[0xa];
    u16 f6e;
    u8 pad70[0xc];
    s32 f7c;
    u8 pad80[0x2c];
    s32 fac;
    UnkNode_0205cd90 *head;
    UnkNode_0205cd90 *cur;
    UnkNode_0205cd90 *prev;
    union {
        u32 time;
        W87Voice *voice;
    } fbc;
    union {
        u8 b;
        u32 w;
    } fc0;
    u8 padc4[4];
    s32 fc8;
    u8 fcc;
};

#define W18_ITER_T UnkStruct_0205cd90
#define W18_NODE_T UnkNode_0205cd90
#define W18_DATA_T UnkEnt_0205cd90
#include <w18/iterlist.h>

extern "C" {

void iSAL2_Noise_Update(UnkStruct_0205cd90 *p, u32 dt);
void iSAL2_SounderGroup_UpdateXfade(UnkStruct_0205cd90 *p, s32 a);

s32 iSAL2_SounderGroup_Update(UnkStruct_0205cd90 *p, u32 dt) {
    if (p->fcc != 0) {
        return 0;
    }
    iSAL2_Noise_Update(p, dt);
    if (p->fc8 == 3) {
        BOOL pending;
        if (p->f7c == 0 || p->fc0.b == 0) {
            goto end;
        }
        p->fbc.time += dt;
        pending = FALSE;
        W18Iter_Reset(p);
        while (W18Iter_Next(p)) {
            UnkEnt_0205cd90 *e = W18Iter_Get(p);
            if (e != NULL && e->f4 == 0) {
                if (e->f0 <= p->fbc.time) {
                    W87Apply(p, e->f28);
                    e->f28->v0d();
                    e->f4 = 1;
                } else {
                    pending = TRUE;
                }
            }
        }
        if (!pending) {
            BOOL done = TRUE;
            W18Iter_Reset(p);
            while (W18Iter_Next(p)) {
                UnkEnt_0205cd90 *e = W18Iter_Get(p);
                if (e != NULL && e->f28->v17()) {
                    done = FALSE;
                    break;
                }
            }
            if (done) {
                p->v16();
            }
        }
    } else if (p->fc8 == 4) {
        u32 i;
        if (p->f7c == 0 || p->fbc.voice == NULL || p->fbc.voice->v17()) {
            goto end;
        }
        i = 0;
        W18Iter_Reset(p);
        while (W18Iter_Next(p)) {
            UnkEnt_0205cd90 *e = W18Iter_Get(p);
            if (i == p->fc0.w && e != NULL && e->f28 != NULL) {
                p->fc0.w++;
                p->fbc.voice = e->f28;
                W87Apply(p, e->f28);
                e->f28->v0d();
                goto end;
            }
            i++;
        }
    } else if (p->fc8 == 0) {
        if (p->f7c != 0) {
            iSAL2_SounderGroup_UpdateXfade(p, 0);
        }
    }
end:
    return 0;
}

}

#pragma thumb reset
