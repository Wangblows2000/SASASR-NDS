// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "engine/Audio/iSAL2_SounderGroup.h"
#include "engine/Audio/iSAL2_Noise.h"

#pragma thumb on

s32 iSAL2_SounderGroup_Pause(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xcc) = 1;
    return 0;
}

s32 iSAL2_SounderGroup_Resume(s32 p0) {
    *(u8 *)((u8 *)p0 + 0xcc) = 0;
    return 0;
}

struct UnkObj_0205ccd8 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13();
    virtual void v14();
};

struct UnkData_0205ccd8_iSAL2_SounderGroup_Stop {
    u8 pad0[0x28];
    UnkObj_0205ccd8 *f28;
};

struct UnkNode_0205ccd8_iSAL2_SounderGroup_Stop {
    UnkData_0205ccd8_iSAL2_SounderGroup_Stop *data;
    UnkNode_0205ccd8_iSAL2_SounderGroup_Stop *next;
};

struct UnkStruct_0205ccd8_iSAL2_SounderGroup_Stop {
    u8 pad0[0xac];
    u32 fac;
    UnkNode_0205ccd8_iSAL2_SounderGroup_Stop *head;
    UnkNode_0205ccd8_iSAL2_SounderGroup_Stop *cur;
    UnkNode_0205ccd8_iSAL2_SounderGroup_Stop *prev;
    s32 fbc;
    u8 fc0;
    u8 pad_c1[0xc8 - 0xc1];
    s32 fc8;
};

#define W18_ITER_T UnkStruct_0205ccd8_iSAL2_SounderGroup_Stop
#define W18_NODE_T UnkNode_0205ccd8_iSAL2_SounderGroup_Stop
#define W18_DATA_T UnkData_0205ccd8_iSAL2_SounderGroup_Stop
/* Intrusive list with embedded iterator, used by the 0x0205b7a0-family objects
 * (head at +0xb0, cur +0xb4, prev +0xb8, count/enable at +0xac).
 * Define W18_ITER_T to the owner struct type before including. */

static inline void W18Iter_Reset(W18_ITER_T *p) {
    p->cur = p->prev = p->head;
}

static inline BOOL W18Iter_IsEnd(W18_ITER_T *p) {
    return p->cur == NULL || p->fac == 0;
}

static inline BOOL W18Iter_Next(W18_ITER_T *p) {
    W18_NODE_T *n = p->cur;
    if (n == NULL) {
        return FALSE;
    }
    p->prev = n;
    p->cur = n->next;
    if (W18Iter_IsEnd(p)) {
        return FALSE;
    }
    return TRUE;
}

static inline W18_DATA_T *W18Iter_Get(W18_ITER_T *p) {
    if (p->cur == NULL) {
        W18Iter_Reset(p);
    }
    return p->cur->data;
}

extern "C" {

s32 iSAL2_SounderGroup_Stop(UnkStruct_0205ccd8_iSAL2_SounderGroup_Stop *p) {
    W18Iter_Reset(p);
    while (W18Iter_Next(p)) {
        UnkData_0205ccd8_iSAL2_SounderGroup_Stop *d = W18Iter_Get(p);
        if (d != NULL && d->f28 != NULL) {
            d->f28->v14();
        }
    }
    if (p->fc8 == 3) {
        p->fc0 = 0;
    } else if (p->fc8 == 2 && p->fc0 == 1) {
        p->fbc = 0;
    }
    return iSAL2_Noise_Stop((u8 *)p);
}

}

#pragma thumb reset

