// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

#pragma thumb on

struct Hash_0203a4f8 { u32 v; };

struct UnkStruct_0203a4f8 {
    const void *vtbl;   /* 0x00 */
    u32 key;            /* 0x04 */
    s32 f8;             /* 0x08 */
    s32 fc;             /* 0x0c */
    s32 f10;            /* 0x10 */
    s32 f14;            /* 0x14 */
    s32 f18;            /* 0x18 */
    s32 f1c;            /* 0x1c */
    u32 f20;            /* 0x20 */
    Hash_0203a4f8 f24;  /* 0x24 */
    Hash_0203a4f8 f28;  /* 0x28 */
    Hash_0203a4f8 f2c;  /* 0x2c */
    u8 f30;             /* 0x30 */
};

extern "C" {

extern void *gAssetCache;
extern void *gResourceManager;
extern u8 Texture_vtable[];
extern char data_02107c20[];
extern char data_02107c28[];
extern char data_02107c34[];

u32 NameHash_FromString(Hash_0203a4f8 *h, const char *s);
UnkStruct_0203a4f8 *AssetCache_Find(void *mgr, Hash_0203a4f8 key);
void *_Znwm(u32 size);
char *STD_CopyString(char *d, const char *s);
char *STD_ConcatenateString(char *d, const char *s);
void ResourceManager_GetResource(void *mgr, Hash_0203a4f8 a, Hash_0203a4f8 b);
void AssetCache_Add(void *mgr, UnkStruct_0203a4f8 *p);

static inline Hash_0203a4f8 MakeHash(Hash_0203a4f8 *t, const char *s)
{
    t->v = NameHash_FromString(t, s);
    return *t;
}

UnkStruct_0203a4f8 *Texture_LoadEx(Hash_0203a4f8 hash, const char *name, s32 a2, s32 a3, s32 a4, u8 a5, Hash_0203a4f8 key)
{
    Hash_0203a4f8 h;
    char buf[0x100];
    UnkStruct_0203a4f8 *p;

    h = MakeHash(&h, name);
    if (key.v == (u32)-1) {
        key.v = hash.v + h.v;
    }
    p = AssetCache_Find(gAssetCache, key);
    if (p != NULL) {
        return p;
    }
    p = (UnkStruct_0203a4f8 *)_Znwm(sizeof(UnkStruct_0203a4f8) + 8);
    if (p != NULL) {
        p->key = key.v;
        p->f8 = 0;
        p->vtbl = Texture_vtable;
        p->fc = 0;
        p->f10 = -1;
        p->f14 = -1;
        p->f18 = -1;
        p->f1c = -1;
        p->f20 = -1;
        p->f24.v = -1;
        p->f28.v = -1;
        p->f2c.v = -1;
    }
    p->f20 = hash.v;
    STD_CopyString(buf, name);
    STD_ConcatenateString(buf, data_02107c20);
    p->f24.v = NameHash_FromString(&p->f24, buf);
    STD_CopyString(buf, name);
    STD_ConcatenateString(buf, data_02107c28);
    p->f2c.v = NameHash_FromString(&p->f2c, buf);
    STD_CopyString(buf, name);
    STD_ConcatenateString(buf, data_02107c34);
    p->f28.v = NameHash_FromString(&p->f28, buf);
    p->f30 = a5;
    p->f18 = -1;
    p->f1c = -1;
    p->fc = a2;
    p->f10 = a3;
    p->f14 = a4;
    if (a5) {
        ResourceManager_GetResource(gResourceManager, hash, p->f24);
        if (p->fc != 7) {
            ResourceManager_GetResource(gResourceManager, hash, p->f2c);
        }
        if (p->fc == 5) {
            ResourceManager_GetResource(gResourceManager, hash, p->f28);
        }
    }
    AssetCache_Add(gAssetCache, p);
    return p;
}

}

#pragma thumb reset
