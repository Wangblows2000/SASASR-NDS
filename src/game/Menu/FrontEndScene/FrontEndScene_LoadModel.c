#include <w12/sndset.h>

#pragma thumb on

extern u8 gHeapUseTemp;
extern u32 gResourceManager;
extern char data_021082e8[];
extern char data_021082f0[];
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
void OS_SPrintf(char *, const char *, ...);
void ResourceManager_LoadPackage(u32, UnkStruct_Handle4, char *);
void FrontEndModel_ResetRenderState(UnkStruct_sndset_item *);
void FrontEndModel_Load(UnkStruct_sndset_item *, UnkStruct_Handle4, char *, UnkStruct_Handle4);

static inline s32 findFree(UnkStruct_sndset *o) {
    s32 i;
    for (i = 0; o->used[i]; i++) {
    }
    return i;
}

void FrontEndScene_LoadModel(UnkStruct_sndset *o, const char *name) {
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, name);
    if (o->count < 2) {
        gHeapUseTemp = 1;
        {
            char buf[0x20] = {0};
            OS_SPrintf(buf, data_021082e8, name);
            ResourceManager_LoadPackage(gResourceManager, h, buf);
        }
        findFree(o);
        FrontEndModel_ResetRenderState(&o->items[0]);
        FrontEndModel_Load(&o->items[0], h, data_021082f0, h);
        o->used[0] = 1;
        o->count++;
        gHeapUseTemp = 0;
    }
}

#pragma thumb reset
