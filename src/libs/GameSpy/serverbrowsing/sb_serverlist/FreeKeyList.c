#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    void *list;
} UnkStruct_020b3e90;

int ArrayLength(void *l);
u32 *ArrayNth(void *l, int i);
void ArrayFree(void *l);
void SBReleaseStr(UnkStruct_020b3e90 *o, u32 key);

void FreeKeyList(UnkStruct_020b3e90 *o) {
    if (o->list != 0) {
        int i;
        for (i = 0; i < ArrayLength(o->list); i++) {
            SBReleaseStr(o, *ArrayNth(o->list, i));
        }
        ArrayFree(o->list);
        o->list = 0;
    }
}

#pragma thumb reset
