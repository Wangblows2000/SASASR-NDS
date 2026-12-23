// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Menu/ScriptParams.h"
#include "engine/Core/Lookup2Hash.h"
#include "engine/Resource/ParamFile.h"
#include "engine/Script/ScriptVm.h"
#include "game/Main/MainLoop.h"
#include "game/Params/FrontEndParams.h"
#include "libs/MSL/common/string.h"

typedef struct W9KRootHdr W9KRootHdr;
typedef struct W9KRoot_ScriptParams_GetGrandPrixCupParam W9KRoot_ScriptParams_GetGrandPrixCupParam;
typedef struct W9KRoot_ScriptParams_GetMissionParam W9KRoot_ScriptParams_GetMissionParam;
typedef struct W9KRoot_ScriptParams_GetMusicParam W9KRoot_ScriptParams_GetMusicParam;
typedef struct W9KRoot_ScriptParams_GetRacerParam W9KRoot_ScriptParams_GetRacerParam;
typedef struct W9KRoot_ScriptParams_GetTrackParam W9KRoot_ScriptParams_GetTrackParam;

struct W9KRootHdr {
    u32 unk0;
    u32 count;      /* 0x04 */
    u32 tab[1];     /* 0x08 */
};

struct W9KRoot_ScriptParams_GetGrandPrixCupParam {
    W9KRootHdr *base;   /* 0x00 */
    u32 count;          /* 0x04 */
    u32 *tab;           /* 0x08 */
    u32 kC;
    u32 k10;
    u32 k14;
    u32 k18;
};

struct W9KRoot_ScriptParams_GetMissionParam {
    W9KRootHdr *base;   /* 0x00 */
    u32 count;          /* 0x04 */
    u32 *tab;           /* 0x08 */
    u32 kC;
    u32 k10;
    u32 k14;
    u32 k18;
};

struct W9KRoot_ScriptParams_GetMusicParam {
    W9KRootHdr *base;   /* 0x00 */
    u32 count;          /* 0x04 */
    u32 *tab;           /* 0x08 */
    u32 kC;
    u32 k10;
    u32 k14;
    u32 k18;
};

struct W9KRoot_ScriptParams_GetRacerParam {
    W9KRootHdr *base;   /* 0x00 */
    u32 count;          /* 0x04 */
    u32 *tab;           /* 0x08 */
    u32 kC;
    u32 k10;
    u32 k14;
    u32 k18;
};

struct W9KRoot_ScriptParams_GetTrackParam {
    W9KRootHdr *base;   /* 0x00 */
    u32 count;          /* 0x04 */
    u32 *tab;           /* 0x08 */
    u32 kC;
    u32 k10;
    u32 k14;
    u32 k18;
};

extern "C" {

static inline W9KEnt *W9KTab_Find(W9KTab *t, u32 key) {
    u32 i;
    for (i = 0; i < t->count; i++) {
        if (key == t->ents[i].key) return &t->ents[i];
    }
    return 0;
}

}
extern "C" {

static inline u32 W9_HashName(const char *s) {
    return Hash_Lookup2((const u8 *)s, strlen(s), 0x04c11db7);
}

}

#pragma thumb on

static inline W9KEnt *Lookup_0204bbf8(W9KRoot_ScriptParams_GetRacerParam *root, u32 k0, u32 k1) {
    void *n = ParamFile_FindTableByKey((ParamFile *)root, 0xb127d352);
    if (n != 0) {
        W9KTab *t = (W9KTab *)ParamTable_FindRowByKey((ParamTable *)n, k0);
        if (t != 0) {
            return W9KTab_Find(t, k1);
        }
    }
    return 0;
}

static inline void ValInitC_0204bbf8(UnkVal_0204bbf8 *v, u32 h, u32 t) {
    v->h.v = h;
    v->type = t;
    ((void (*)(UnkHandle_0204bbf8, u32))ScriptValue_AddRef)(v->h, t);
}

void ScriptParams_GetRacerParam(void *self, UnkMsg_0204bbf8 *m) {
    u32 k0;
    u32 k1;
    u32 key;
    W9KRoot_ScriptParams_GetRacerParam *root;

    if (gFrontEndParams == 0) {
        return;
    }
    k0 = m->args[0];
    k1 = m->args[1];
    key = m->args[2];
    root = ((W9KRoot_ScriptParams_GetRacerParam * (*)(void *))FrontEndParams_GetFile)(gFrontEndParams);
    switch (key) {
    case 0xfbe46712: {
        UnkVal_0204bbf8 v;
        W9KEnt *e = Lookup_0204bbf8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 2;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0x1e2a64fb: {
        UnkVal_0204bbf8 v;
        W9KEnt *e = Lookup_0204bbf8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xb7459825: {
        UnkVal_0204bbf8 v;
        const char *s = data_02108454;
        W9KEnt *e = Lookup_0204bbf8(root, k0, k1);
        if (e != 0) {
            s = (const char *)e->value;
        }
        ValInitC_0204bbf8(&v, ((u32 (*)(const char *))VMRefString_Create)(s) + 2, 5);
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xd1c08cc0: {
        UnkVal_0204bbf8 v;
        W9KEnt *e = Lookup_0204bbf8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    }
}

#pragma thumb reset

extern "C" {

}
extern "C" {

}

#pragma thumb on

static inline W9KEnt *Lookup_0204bde8(W9KRoot_ScriptParams_GetTrackParam *root, u32 k0, u32 k1) {
    void *n = ParamFile_FindTableByKey((ParamFile *)root, 0x4379561a);
    if (n != 0) {
        W9KTab *t = (W9KTab *)ParamTable_FindRowByKey((ParamTable *)n, k0);
        if (t != 0) {
            return W9KTab_Find(t, k1);
        }
    }
    return 0;
}

static inline void ValInitC_0204bde8(UnkVal_0204bde8 *v, u32 h, u32 t) {
    v->h.v = h;
    v->type = t;
    ((void (*)(UnkHandle_0204bde8, u32))ScriptValue_AddRef)(v->h, t);
}

void ScriptParams_GetTrackParam(void *self, UnkMsg_0204bde8 *m) {
    u32 k0;
    u32 k1;
    u32 key;
    W9KRoot_ScriptParams_GetTrackParam *root;

    if (gFrontEndParams == 0) {
        return;
    }
    k0 = m->args[0];
    k1 = m->args[1];
    key = m->args[2];
    root = ((W9KRoot_ScriptParams_GetTrackParam * (*)(void *))FrontEndParams_GetFile)(gFrontEndParams);
    switch (key) {
    case 0xfbe46712: {
        UnkVal_0204bde8 v;
        W9KEnt *e = Lookup_0204bde8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 2;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0x1e2a64fb: {
        UnkVal_0204bde8 v;
        W9KEnt *e = Lookup_0204bde8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xb7459825: {
        UnkVal_0204bde8 v;
        const char *s = data_02108454;
        W9KEnt *e = Lookup_0204bde8(root, k0, k1);
        if (e != 0) {
            s = (const char *)e->value;
        }
        ValInitC_0204bde8(&v, ((u32 (*)(const char *))VMRefString_Create)(s) + 2, 5);
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xd1c08cc0: {
        UnkVal_0204bde8 v;
        W9KEnt *e = Lookup_0204bde8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    }
}

#pragma thumb reset

extern "C" {

}
extern "C" {

}

#pragma thumb on

static inline W9KEnt *Lookup_0204bfd8(W9KRoot_ScriptParams_GetMusicParam *root, u32 k0, u32 k1) {
    void *n = ParamFile_FindTableByKey((ParamFile *)root, 0x740de82b);
    if (n != 0) {
        W9KTab *t = (W9KTab *)ParamTable_FindRowByKey((ParamTable *)n, k0);
        if (t != 0) {
            return W9KTab_Find(t, k1);
        }
    }
    return 0;
}

static inline void ValInitC_0204bfd8(UnkVal_0204bfd8 *v, u32 h, u32 t) {
    v->h.v = h;
    v->type = t;
    ((void (*)(UnkHandle_0204bfd8, u32))ScriptValue_AddRef)(v->h, t);
}

void ScriptParams_GetMusicParam(void *self, UnkMsg_0204bfd8 *m) {
    u32 k0;
    u32 k1;
    u32 key;
    W9KRoot_ScriptParams_GetMusicParam *root;

    if (gFrontEndParams == 0) {
        return;
    }
    k0 = m->args[0];
    k1 = m->args[1];
    key = m->args[2];
    root = ((W9KRoot_ScriptParams_GetMusicParam * (*)(void *))FrontEndParams_GetFile)(gFrontEndParams);
    switch (key) {
    case 0xfbe46712: {
        UnkVal_0204bfd8 v;
        W9KEnt *e = Lookup_0204bfd8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 2;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0x1e2a64fb: {
        UnkVal_0204bfd8 v;
        W9KEnt *e = Lookup_0204bfd8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xb7459825: {
        UnkVal_0204bfd8 v;
        const char *s = data_02108454;
        W9KEnt *e = Lookup_0204bfd8(root, k0, k1);
        if (e != 0) {
            s = (const char *)e->value;
        }
        ValInitC_0204bfd8(&v, ((u32 (*)(const char *))VMRefString_Create)(s) + 2, 5);
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xd1c08cc0: {
        UnkVal_0204bfd8 v;
        W9KEnt *e = Lookup_0204bfd8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    }
}

#pragma thumb reset

extern "C" {

}
extern "C" {

}

#pragma thumb on

static inline W9KEnt *Lookup_0204c1c8(W9KRoot_ScriptParams_GetGrandPrixCupParam *root, u32 k0, u32 k1) {
    void *n = ParamFile_FindTableByKey((ParamFile *)root, 0x149d74f6);
    if (n != 0) {
        W9KTab *t = (W9KTab *)ParamTable_FindRowByKey((ParamTable *)n, k0);
        if (t != 0) {
            return W9KTab_Find(t, k1);
        }
    }
    return 0;
}

static inline void ValInitC_0204c1c8(UnkVal_0204c1c8 *v, u32 h, u32 t) {
    v->h.v = h;
    v->type = t;
    ((void (*)(UnkHandle_0204c1c8, u32))ScriptValue_AddRef)(v->h, t);
}

void ScriptParams_GetGrandPrixCupParam(void *self, UnkMsg_0204c1c8 *m) {
    u32 k0;
    u32 k1;
    u32 key;
    W9KRoot_ScriptParams_GetGrandPrixCupParam *root;

    if (gFrontEndParams == 0) {
        return;
    }
    k0 = m->args[0];
    k1 = m->args[1];
    key = m->args[2];
    root = ((W9KRoot_ScriptParams_GetGrandPrixCupParam * (*)(void *))FrontEndParams_GetFile)(gFrontEndParams);
    switch (key) {
    case 0xfbe46712: {
        UnkVal_0204c1c8 v;
        W9KEnt *e = Lookup_0204c1c8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 2;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0x1e2a64fb: {
        UnkVal_0204c1c8 v;
        W9KEnt *e = Lookup_0204c1c8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xb7459825: {
        UnkVal_0204c1c8 v;
        const char *s = data_02108454;
        W9KEnt *e = Lookup_0204c1c8(root, k0, k1);
        if (e != 0) {
            s = (const char *)e->value;
        }
        ValInitC_0204c1c8(&v, ((u32 (*)(const char *))VMRefString_Create)(s) + 2, 5);
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xd1c08cc0: {
        UnkVal_0204c1c8 v;
        W9KEnt *e = Lookup_0204c1c8(root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    }
}

#pragma thumb reset

extern "C" {

}
extern "C" {

}

#pragma thumb on

static inline W9KEnt *Lookup_0204c3b8(W9KRoot_ScriptParams_GetMissionParam *root, u32 k0, u32 k1) {
    void *n = ParamFile_FindTableByKey((ParamFile *)root, 0xf09346b6);
    if (n != 0) {
        W9KTab *t = (W9KTab *)ParamTable_FindRowByKey((ParamTable *)n, k0);
        if (t != 0) {
            return W9KTab_Find(t, k1);
        }
    }
    return 0;
}

static inline void ValInitC_0204c3b8(UnkVal_0204c3b8 *v, u32 h, u32 t) {
    v->h.v = h;
    v->type = t;
    ((void (*)(UnkHandle_0204c3b8, u32))ScriptValue_AddRef)(v->h, t);
}

void ScriptParams_GetMissionParam(void *self, UnkMsg_0204c3b8 *m) {
    u32 k0;
    u32 k1;
    u32 key;
    W9KRoot_ScriptParams_GetMissionParam root;

    if (gFrontEndParams == 0) {
        return;
    }
    k0 = m->args[0];
    k1 = m->args[1];
    key = m->args[2];
    root = *((W9KRoot_ScriptParams_GetMissionParam * (*)(void *))FrontEndParams_GetMissionFile)(gFrontEndParams);
    switch (key) {
    case 0xfbe46712: {
        UnkVal_0204c3b8 v;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 2;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0x1e2a64fb: {
        UnkVal_0204c3b8 v;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xb7459825: {
        UnkVal_0204c3b8 v;
        const char *s = data_02108454;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        if (e != 0) {
            s = (const char *)e->value;
        }
        ValInitC_0204c3b8(&v, ((u32 (*)(const char *))VMRefString_Create)(s) + 2, 5);
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    case 0xd1c08cc0: {
        UnkVal_0204c3b8 v;
        W9KEnt *e = Lookup_0204c3b8(&root, k0, k1);
        v.h.v = e != 0 ? e->value : 0;
        v.type = 3;
        ScriptVariant_Assign((u8 *)&m->out, (u8 *)&v);
        ScriptVariant_dtor((s32)&v);
        break;
    }
    }
}

#pragma thumb reset

