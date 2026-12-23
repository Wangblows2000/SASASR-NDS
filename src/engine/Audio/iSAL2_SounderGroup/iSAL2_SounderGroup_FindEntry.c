#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x28];
    void *f28;
} UnkData_0205d2ec;

typedef struct UnkNode_0205d2ec {
    UnkData_0205d2ec *data;
    struct UnkNode_0205d2ec *next;
} UnkNode_0205d2ec;

typedef struct {
    u8 pad0[0xac];
    u32 fac;
    UnkNode_0205d2ec *head;
    UnkNode_0205d2ec *cur;
    UnkNode_0205d2ec *prev;
} UnkStruct_0205d2ec;

#define W18_ITER_T UnkStruct_0205d2ec
#define W18_NODE_T UnkNode_0205d2ec
#define W18_DATA_T UnkData_0205d2ec
#include <w18/iterlist.h>

UnkData_0205d2ec *iSAL2_SounderGroup_FindEntry(UnkStruct_0205d2ec *p, void *key) {
    W18Iter_Reset(p);
    while (W18Iter_Next(p)) {
        UnkData_0205d2ec *d = W18Iter_Get(p);
        if (d != NULL && d->f28 == key) {
            return d;
        }
    }
    return NULL;
}

#pragma thumb reset
