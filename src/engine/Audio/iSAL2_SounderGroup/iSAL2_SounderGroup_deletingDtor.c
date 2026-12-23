#include <nitro/types.h>

#pragma thumb on

typedef struct UnkNode_0205c524 {
    u8 pad0[4];
    struct UnkNode_0205c524 *next;
} UnkNode_0205c524;

typedef struct {
    void *vtbl;
    u8 pad4[0xac - 4];
    u32 fac;
    UnkNode_0205c524 *head;
    UnkNode_0205c524 *cur;
    UnkNode_0205c524 *prev;
} UnkStruct_0205c524;

extern u8 iSAL2_SounderGroup_vtable[];

void iSAL2_Noise_dtorBase(UnkStruct_0205c524 *p);
void _ZdlPv(void *p);

static inline void Reset_0205c524(UnkStruct_0205c524 *p) {
    p->cur = p->prev = p->head;
}

static inline BOOL IsEnd_0205c524(UnkStruct_0205c524 *p) {
    return p->cur == NULL || p->fac == 0;
}

static inline BOOL Next_0205c524(UnkStruct_0205c524 *p) {
    UnkNode_0205c524 *n = p->cur;
    if (n == NULL) {
        return FALSE;
    }
    p->prev = n;
    p->cur = n->next;
    if (IsEnd_0205c524(p)) {
        return FALSE;
    }
    return TRUE;
}

UnkStruct_0205c524 *iSAL2_SounderGroup_deletingDtor(UnkStruct_0205c524 *p) {
    UnkNode_0205c524 *n;
    p->vtbl = iSAL2_SounderGroup_vtable;
    Reset_0205c524(p);
    while (Next_0205c524(p)) {
        if (p->cur == NULL) {
            Reset_0205c524(p);
        }
    }
    for (n = p->head; n != NULL; n = n->next) {
    }
    iSAL2_Noise_dtorBase(p);
    _ZdlPv(p);
    return p;
}

#pragma thumb reset
