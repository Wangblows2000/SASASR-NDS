#include <nitro/types.h>
#include "engine/Resource/ResourceManager.h"
#include "engine/Core/NameHash.h"
#include "engine/Graphics/Ui/UiTexture.h"
#include "engine/Resource/File.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/Runtime/cplus/exception_support.h"

typedef struct FileId_02005810 FileId_02005810;
typedef struct UnkObj_02005b18 UnkObj_02005b18;
typedef struct UnkObj_02005bbc UnkObj_02005bbc;
typedef struct UnkStruct_02005e6c_Obj UnkStruct_02005e6c_Obj;

struct UnkObj_02005bbc {
    u32 unk0;
    void *unk4;
};

struct UnkStruct_02005e6c_Obj {
    u32 unk0;
    u32 unk4;
    u32 unk8;
};

struct UnkObj_02005b18 {
    u32 unk0;
    void *unk4;
};

struct FileId_02005810 { s32 a; s32 b; };

#pragma thumb on
ResourceManager *ResourceManager_ctor(u8 *p)
{
    u32 *q = (u32 *)p;
    do {
        *q = 0xFFFFFFFF;
        q += 4;
    } while (q < (u32 *)(p + 0x400));
    *(u32 *)(p + 0x400) = 0;
    return (ResourceManager *)p;
}

static inline BOOL IsTok_02005810(char c)
{
    return c >= 0x21 && c <= 0x7a;
}

static inline BOOL GetTok_02005810(const char **ps, char *buf)
{
    while (!IsTok_02005810(**ps)) {
        if (**ps == 0) {
            return FALSE;
        }
        (*ps)++;
    }
    while (IsTok_02005810(**ps)) {
        *buf++ = **ps;
        (*ps)++;
    }
    *buf = 0;
    return TRUE;
}

static inline ResourcePackage *Find_02005810(ResourceManager *o, NameHash key)
{
    s32 n;
    s32 i;
    if (key.hash == (u32)-1) {
        return NULL;
    }
    n = o->numPackages;
    for (i = 0; i < n; i++) {
        ResourcePackage *e = &o->packages[i];
        if (e->key.hash == key.hash) {
            return e;
        }
    }
    return NULL;
}

void ResourceManager_LoadPackage(ResourceManager *o, NameHash key, const char *src)
{
    char buf[0x100];
    FSFile file;
    FileReader p;
    const char *s;
    NameHash k;
    ResourcePackage *e;
    s32 i;
    u8 was;

    k = key;
    e = Find_02005810(o, k);
    if (e != NULL) {
        e->refCount++;
        return;
    }
    e = &o->packages[o->numPackages];
    o->numPackages++;
    e->key = k;
    e->numItems = 0;
    e->items = NULL;
    e->refCount = 1;
    was = gHeapUseTemp;
    if (!was) {
        gHeapUseTemp = 1;
    }
    FileReader_ctor((u8 *)&p);
    FileReader_LoadByPath(&p, src, 1, 0);
    if (!was) {
        gHeapUseTemp = 0;
    }
    s = p.data;
    while (GetTok_02005810(&s, buf)) {
        e->numItems++;
        GetTok_02005810(&s, buf);
    }
    i = 0;
    e->items = __cxa_vec_new(e->numItems, sizeof(ResourceItem), 0, ((void (*)(void *))ResourceItem_ctor), 0);
    s = p.data;
    while (GetTok_02005810(&s, buf)) {
        {
            ResourceItem *items = e->items;
            items[i].name.hash = NameHash_FromString(&items[i], buf);
        }
        e->items[i].package.hash = key.hash;
        GetTok_02005810(&s, buf);
        e->items[i].refCount = 0;
        e->items[i].file = 0;
        FS_InitFile((UnkStruct_020cb280 *)&file);
        if (FS_ConvertPathToFileID((SpeechQueueEntry *)&(*(FileId_02005810 *)&e->items[i].fileId), buf) && ((BOOL (*)(FSFile *, FileId_02005810))FS_OpenFileFast)(&file, (*(FileId_02005810 *)&e->items[i].fileId))) {
            e->items[i].fileSize = ((s32 (*)(FSFile *))FS_GetLength)(&file);
            FS_CloseFile((s32)&file);
        } else {
            e->items[i].fileSize = -1;
            for (;;) {
            }
        }
        i++;
    }
    FileReader_FreeData((u8 *)&p);
    FileReader_dtor((UnkStruct_02005334 *)&p);
}

void ResourceItem_ctor(u8 *p0) {
    *(u32 *)p0 = -1;
    *(u32 *)((u8 *)p0 + 0x4) = -1;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void _ZdaPv(void *p);

static inline ResourcePackage *Find(ResourceManager *m, NameHash h, s32 *outIdx) {
    s32 i;
    if (h.hash == (u32)-1) {
        return NULL;
    }
    for (i = 0; i < m->numPackages; i++) {
        ResourcePackage *e = &m->packages[i];
        if (e->key.hash == h.hash) {
            *outIdx = i;
            return e;
        }
    }
    return NULL;
}

void ResourceManager_UnloadPackage(ResourceManager *m, NameHash h) {
    s32 idx;
    ResourcePackage *e = Find(m, h, &idx);
    if (--e->refCount == 0) {
        _ZdaPv(e->items);
        m->numPackages--;
        {
            ResourcePackage *src = &m->packages[m->numPackages];
            ResourcePackage *dst = &m->packages[idx];
            dst->key.hash = src->key.hash;
            dst->items = src->items;
            dst->numItems = src->numItems;
            dst->refCount = src->refCount;
        }
    }
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

/* Resource manager around 0x02005xxx: 64 entries of 16 bytes, count at +0x400. */

static inline ResourcePackage *ResMgr_FindEntry(ResourceManager *m, NameHash h) {
    s32 i;
    if (h.hash == (u32)-1) {
        return NULL;
    }
    for (i = 0; i < m->numPackages; i++) {
        ResourcePackage *e = &m->packages[i];
        if (e->key.hash == h.hash) {
            return e;
        }
    }
    return NULL;
}

static inline s32 ResMgr_FindRec(ResourcePackage *e, NameHash h) {
    s32 i;
    for (i = 0; i < e->numItems; i++) {
        ResourceItem *r = &e->items[i];
        if (r->name.hash == h.hash) {
            return i;
        }
    }
    return -1;
}

#pragma thumb on

void *_Znwm(u32 size);

/* The entry lookup goes through a second inline level; called directly, the
 * entry pointer and the record offset swap r4/r5. */
static inline ResourcePackage *GetEntry(ResourceManager *m, NameHash h) {
    return ResMgr_FindEntry(m, h);
}

void *ResourceManager_GetResource(ResourceManager *m, NameHash a, NameHash b) {
    ResourcePackage *e = GetEntry(m, a);
    s32 idx = ResMgr_FindRec(e, b);
    if (e->items[idx].refCount == 0) {
        void *p = _Znwm(0x1c);
        if (p != NULL) {
            p = FileReader_ctor((u8 *)p);
        }
        e->items[idx].file = p;
        if (!FileReader_LoadById((Obj_02005668 *)e->items[idx].file, (SpeechQueueEntry *)&e->items[idx].fileId, 0, 0)) {
            for (;;) {
            }
        }
    }
    e->items[idx].refCount++;
    return ((UnkObj_02005b18 *)e->items[idx].file)->unk4;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

/* Resource manager around 0x02005xxx: 64 entries of 16 bytes, count at +0x400. */

#pragma thumb on

/* The entry lookup goes through a second inline level; called directly, the
 * entry pointer and the record offset swap r4/r5. */

void *ResourceManager_GetCompressedResource(ResourceManager *m, NameHash a, NameHash b) {
    ResourcePackage *e = GetEntry(m, a);
    s32 idx = ResMgr_FindRec(e, b);
    if (e->items[idx].refCount == 0) {
        void *p = _Znwm(0x1c);
        if (p != NULL) {
            p = FileReader_ctor((u8 *)p);
        }
        e->items[idx].file = p;
        if (!FileReader_LoadById((Obj_02005668 *)e->items[idx].file, (SpeechQueueEntry *)&e->items[idx].fileId, 0, 1)) {
            for (;;) {
            }
        }
    }
    e->items[idx].refCount++;
    return ((UnkObj_02005bbc *)e->items[idx].file)->unk4;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

#pragma thumb on

void _ZdlPv(void *p);

static inline ResourcePackage *FindEntry(ResourceManager *m, NameHash h) {
    s32 i;
    if (h.hash == (u32)-1) {
        return NULL;
    }
    for (i = 0; i < m->numPackages; i++) {
        ResourcePackage *e = &m->packages[i];
        if (e->key.hash == h.hash) {
            return e;
        }
    }
    return NULL;
}

static inline s32 FindRec(ResourcePackage *e, NameHash h) {
    s32 i;
    for (i = 0; i < e->numItems; i++) {
        ResourceItem *r = &e->items[i];
        if (r->name.hash == h.hash) {
            return i;
        }
    }
    return -1;
}

s32 ResourceManager_ReleaseResource(ResourceManager *m, NameHash a, NameHash b) {
    ResourcePackage *e = FindEntry(m, a);
    s32 idx = FindRec(e, b);
    void *obj;

    e->items[idx].refCount--;
    if (e->items[idx].refCount == 0) {
        FileReader_FreeData((u8 *)e->items[idx].file);
        obj = e->items[idx].file;
        if (obj != NULL) {
            FileReader_dtor(obj);
            _ZdlPv(obj);
        }
        e->items[idx].file = NULL;
    }
    return e->items[idx].refCount;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

/* Resource manager around 0x02005xxx: 64 entries of 16 bytes, count at +0x400. */

#pragma thumb on

s32 ResourceManager_ReadResource(ResourceManager *m, NameHash a, NameHash b, void *dst, s32 len, u8 flag) {
    FileReader r;
    s32 ret;
    ResourcePackage *e = ResMgr_FindEntry(m, a);
    s32 idx = ResMgr_FindRec(e, b);
    FileReader_ctor((u8 *)&r);
    FileReader_Open((Obj_02005374 *)&r, (SpeechQueueEntry *)&e->items[idx].fileId);
    if (flag) {
        ret = FileReader_ReadCompressed((Obj_0200551c *)&r, dst, len);
    } else {
        ret = FileReader_Read((UnkStruct_02005468 *)&r, dst, len);
    }
    FileReader_Close((UnkStruct_02005620 *)&r);
    FileReader_dtor((UnkStruct_02005334 *)&r);
    return ret;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

/* Resource manager around 0x02005xxx: 64 entries of 16 bytes, count at +0x400. */

#pragma thumb on

FSFileID ResourceManager_GetFileId(ResourceManager *m, NameHash a, NameHash b) {
    ResourcePackage *e = ResMgr_FindEntry(m, a);
    s32 idx = ResMgr_FindRec(e, b);
    return e->items[idx].fileId;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

/* Resource manager around 0x02005xxx: 64 entries of 16 bytes, count at +0x400. */

#pragma thumb on

u32 ResourceManager_GetFileSize(ResourceManager *m, NameHash a, NameHash b) {
    ResourcePackage *e = ResMgr_FindEntry(m, a);
    s32 idx = ResMgr_FindRec(e, b);
    return e->items[idx].fileSize;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

/* Resource manager around 0x02005xxx: 64 entries of 16 bytes, count at +0x400. */

#pragma thumb on

u32 ResourceManager_GetDataSize(ResourceManager *m, NameHash a, NameHash b) {
    ResourcePackage *e = ResMgr_FindEntry(m, a);
    s32 idx = ResMgr_FindRec(e, b);
    return ((UnkStruct_02005e6c_Obj *)e->items[idx].file)->unk8;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

/* Resource manager around 0x02005xxx: 64 entries of 16 bytes, count at +0x400. */

#pragma thumb on

BOOL ResourceManager_IsPackageLoaded(ResourceManager *m, NameHash h) {
    s32 i;
    if (m->numPackages == 0) {
        return FALSE;
    }
    if (h.hash == (u32)-1) {
        return FALSE;
    }
    for (i = 0; i < m->numPackages; i++) {
        ResourcePackage *e = &m->packages[i];
        if (e->key.hash == h.hash) {
            return TRUE;
        }
    }
    return FALSE;
}

#pragma thumb reset

/* 4-byte handle passed by value (CW spills it and loads through its address). */

/* Resource manager around 0x02005xxx: 64 entries of 16 bytes, count at +0x400. */

#pragma thumb on

BOOL ResourceManager_HasResource(ResourceManager *m, NameHash a, NameHash b) {
    ResourcePackage *e = ResMgr_FindEntry(m, a);
    if (e == NULL) {
        return FALSE;
    }
    if (ResMgr_FindRec(e, b) < 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset

