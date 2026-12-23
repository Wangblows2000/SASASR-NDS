#include <nitro/types.h>

typedef struct { u32 v; } UnkHash_0200efec;

extern char data_02103f30[];
extern char data_02103f3c[];
extern void *gResourceManager;
extern void *gAssetCache;
extern u8 gHeapUseTemp;

void OS_SPrintf(char *, const char *, ...);
u32 NameHash_FromString(UnkHash_0200efec *, const char *);
BOOL ResourceManager_HasResource(void *, UnkHash_0200efec, UnkHash_0200efec);
void *ResourceManager_GetCompressedResource(void *, UnkHash_0200efec, UnkHash_0200efec);
void ResourceManager_ReleaseResource(void *, UnkHash_0200efec, UnkHash_0200efec);
void *ModelData_Load(UnkHash_0200efec, const char *, void *, UnkHash_0200efec, u8, u8);
u32 Model_CreateWithLods(void **arr, s32 n);
void AssetCache_Release(void *, void *);

#pragma thumb on


static inline UnkHash_0200efec NoneH_0200efec(void)
{
    UnkHash_0200efec t;
    t.v = -1;
    return t;
}

static inline UnkHash_0200efec MkHash_0200efec(const char *str)
{
    UnkHash_0200efec t;
    t.v = NameHash_FromString(&t, str);
    return t;
}

void Entity_CreateModel(void *self, UnkHash_0200efec h, const char *name, u32 *out, u8 flag)
{
    char buf1[0x100];
    char buf2[0x100];
    void *arr[16];
    UnkHash_0200efec h1;
    UnkHash_0200efec h2;
    void *r;
    s32 n;
    s32 i;

    n = 1;
    OS_SPrintf(buf1, data_02103f30, name);
    h1.v = NameHash_FromString(&h1, buf1);
    if (ResourceManager_HasResource(gResourceManager, h, h1)) {
        gHeapUseTemp = 1;
        r = ResourceManager_GetCompressedResource(gResourceManager, h, h1);
        gHeapUseTemp = 0;
    } else {
        r = 0;
    }
    arr[0] = ModelData_Load(h, name, 0, NoneH_0200efec(), 0, 0);
    if (flag) {
        for (; n < 16; n++) {
            OS_SPrintf(buf2, data_02103f3c, name, n);
            h2 = MkHash_0200efec(buf2);
            if (!ResourceManager_HasResource(gResourceManager, h, h2)) {
                break;
            }
            arr[n] = ModelData_Load(h, buf2, r, NoneH_0200efec(), 0, 0);
        }
    }
    *out = Model_CreateWithLods(arr, n);
    for (i = 0; i < n; i++) {
        if (arr[i] != 0) {
            AssetCache_Release(gAssetCache, arr[i]);
        }
    }
    if (r != 0) {
        ResourceManager_ReleaseResource(gResourceManager, h, h1);
    }
}

#pragma thumb reset
