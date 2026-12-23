#include <nitro/types.h>
#include "game/Entities/Entity.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Model/Model.h"
#include "engine/Model/ModelData.h"
#include "engine/Resource/AssetCache.h"
#include "engine/Resource/ResourceManager.h"
#include "game/Items/Projectile.h"
#include "game/Racer/Racer.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct UnkStruct_020051b0_AssetCache_Release UnkStruct_020051b0_AssetCache_Release;

#pragma thumb on

static inline NameHash NoneH_0200efec(void)
{
    NameHash t;
    t.hash = -1;
    return t;
}

static inline NameHash MkHash_0200efec(const char *str)
{
    NameHash t;
    t.hash = NameHash_FromString(&t, str);
    return t;
}

void Entity_CreateModel(void *self, NameHash h, const char *name, u32 *out, u8 flag)
{
    char buf1[0x100];
    char buf2[0x100];
    void *arr[16];
    NameHash h1;
    NameHash h2;
    void *r;
    s32 n;
    s32 i;

    n = 1;
    OS_SPrintf(buf1, data_02103f30, name);
    h1.hash = NameHash_FromString(&h1, buf1);
    if (ResourceManager_HasResource(gResourceManager, h, h1)) {
        gHeapUseTemp = 1;
        r = ResourceManager_GetCompressedResource(gResourceManager, h, h1);
        gHeapUseTemp = 0;
    } else {
        r = 0;
    }
    arr[0] = ((void * (*)(NameHash, const char *, void *, NameHash, u8, u8))ModelData_Load)(h, name, 0, NoneH_0200efec(), 0, 0);
    if (flag) {
        for (; n < 16; n++) {
            OS_SPrintf(buf2, data_02103f3c, name, n);
            h2 = MkHash_0200efec(buf2);
            if (!ResourceManager_HasResource(gResourceManager, h, h2)) {
                break;
            }
            arr[n] = ((void * (*)(NameHash, const char *, void *, NameHash, u8, u8))ModelData_Load)(h, buf2, r, NoneH_0200efec(), 0, 0);
        }
    }
    *out = ((u32 (*)(void **, s32))Model_CreateWithLods)(arr, n);
    for (i = 0; i < n; i++) {
        if (arr[i] != 0) {
            AssetCache_Release((UnkStruct_020051b0_AssetCache_Release *)gAssetCache, arr[i]);
        }
    }
    if (r != 0) {
        ResourceManager_ReleaseResource(gResourceManager, h, h1);
    }
}

#pragma thumb reset
