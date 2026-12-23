#ifndef ENGINE_RESOURCE_RESOURCEMANAGER_H
#define ENGINE_RESOURCE_RESOURCEMANAGER_H

#include <nitro/types.h>
#include "base.h"
#include "engine/Core/NameHash.h"

typedef struct FSFileID FSFileID;
typedef struct FileReader FileReader;
typedef struct NameHash NameHash;
typedef struct ResourceItem ResourceItem;
typedef struct ResourceManager ResourceManager;
typedef struct ResourcePackage ResourcePackage;

struct FSFileID {
    /* 000 */ void *arc;
    /* 004 */ u32 file_id;
};

struct FileReader {
    /* 000 */ s32 length;  /* 1 = no file */
    /* 004 */ void *data;
    /* 008 */ s32 dataSize;  /* counts the added zero byte for plain files */
    /* 00c */ union { u8 *buffer; u8 isOpen; };  /* download play : card */
    /* 010 */ union { s32 bufferSize; FSFileID fileId; };  /* 8 bytes */
    /* 018 */ s32 pos;  /* set to 0 by Open; Read does not advance it */
};

struct ResourceItem {
    /* 000 */ NameHash name;
    /* 004 */ NameHash package;
    /* 008 */ FileReader *file;
    /* 00c */ s32 fileSize;
    /* 010 */ FSFileID fileId;
    /* 018 */ s32 refCount;
};

struct ResourcePackage {
    /* 000 */ NameHash key;  /* 1 = free */
    /* 004 */ ResourceItem *items;
    /* 008 */ s32 numItems;
    /* 00c */ s32 refCount;
};

struct ResourceManager {
    /* 000 */ ResourcePackage packages[64];
    /* 400 */ s32 numPackages;
};

#ifdef __cplusplus
extern "C" {
#endif

ResourceManager *ResourceManager_ctor(u8 *p);
void ResourceManager_LoadPackage(ResourceManager *o, NameHash key, const char *src);
void ResourceItem_ctor(u8 *p0);
void ResourceManager_UnloadPackage(ResourceManager *m, NameHash h);
void *ResourceManager_GetResource(ResourceManager *m, NameHash a, NameHash b);
void *ResourceManager_GetCompressedResource(ResourceManager *m, NameHash a, NameHash b);
s32 ResourceManager_ReleaseResource(ResourceManager *m, NameHash a, NameHash b);
s32 ResourceManager_ReadResource(ResourceManager *m, NameHash a, NameHash b, void *dst, s32 len, u8 flag);
FSFileID ResourceManager_GetFileId(ResourceManager *m, NameHash a, NameHash b);
u32 ResourceManager_GetFileSize(ResourceManager *m, NameHash a, NameHash b);
u32 ResourceManager_GetDataSize(ResourceManager *m, NameHash a, NameHash b);
BOOL ResourceManager_IsPackageLoaded(ResourceManager *m, NameHash h);
BOOL ResourceManager_HasResource(ResourceManager *m, NameHash a, NameHash b);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_RESOURCE_RESOURCEMANAGER_H */
