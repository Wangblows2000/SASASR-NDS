#include <nitro/types.h>

#pragma thumb on

typedef struct UnkNode_0205c490 {
    u8 pad0[4];
    struct UnkNode_0205c490 *next;
} UnkNode_0205c490;

typedef struct {
    void *vtbl;
    u8 pad4[0xac - 4];
    u32 fac;
    UnkNode_0205c490 *head;
    UnkNode_0205c490 *cur;
    UnkNode_0205c490 *prev;
} UnkStruct_0205c490;

extern u8 iSAL2_SounderGroup_vtable[];

void iSAL2_Noise_dtorBase(UnkStruct_0205c490 *p);

static inline void Reset_0205c490(UnkStruct_0205c490 *p) {
    p->cur = p->prev = p->head;
}

static inline BOOL IsEnd_0205c490(UnkStruct_0205c490 *p) {
    return p->cur == NULL || p->fac == 0;
}

static inline BOOL Next_0205c490(UnkStruct_0205c490 *p) {
    UnkNode_0205c490 *n = p->cur;
    if (n == NULL) {
        return FALSE;
    }
    p->prev = n;
    p->cur = n->next;
    if (IsEnd_0205c490(p)) {
        return FALSE;
    }
    return TRUE;
}

UnkStruct_0205c490 *iSAL2_SounderGroup_dtor(UnkStruct_0205c490 *p) {
    UnkNode_0205c490 *n;
    p->vtbl = iSAL2_SounderGroup_vtable;
    Reset_0205c490(p);
    while (Next_0205c490(p)) {
        if (p->cur == NULL) {
            Reset_0205c490(p);
        }
    }
    for (n = p->head; n != NULL; n = n->next) {
    }
    iSAL2_Noise_dtorBase(p);
    return p;
}

#pragma thumb reset
