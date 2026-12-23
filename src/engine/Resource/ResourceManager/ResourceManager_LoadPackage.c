#include <nitro/types.h>

typedef struct { u32 v; } Hash_02005810;
typedef struct { s32 a; s32 b; } FileId_02005810;
typedef struct { u8 data[0x48]; } File_02005810;

typedef struct Item_02005810 {
    u32 hash;
    Hash_02005810 group;
    s32 f8;
    s32 len;
    FileId_02005810 id;
    s32 f18;
} Item_02005810;

typedef struct Entry_02005810 {
    Hash_02005810 key;
    Item_02005810 *items;
    s32 count;
    s32 refs;
} Entry_02005810;

typedef struct Table_02005810 {
    Entry_02005810 tab[64];
    s32 n;
} Table_02005810;

typedef struct Parser_02005810 {
    u32 f0;
    const char *text;
    u8 pad[0x14];
} Parser_02005810;

extern u8 gHeapUseTemp;

void FileReader_ctor(Parser_02005810 *p);
void FileReader_LoadByPath(Parser_02005810 *p, const char *s, s32 a, s32 b);
void FileReader_FreeData(Parser_02005810 *p);
void FileReader_dtor(Parser_02005810 *p);
void ResourceItem_ctor(void *p);
void *__cxa_vec_new(s32 n, u32 size, s32 a, void (*ctor)(void *), s32 b);
u32 NameHash_FromString(Item_02005810 *h, const char *s);
void FS_InitFile(File_02005810 *f);
BOOL FS_ConvertPathToFileID(FileId_02005810 *id, const char *path);
BOOL FS_OpenFileFast(File_02005810 *f, FileId_02005810 id);
s32 FS_GetLength(File_02005810 *f);
void FS_CloseFile(File_02005810 *f);

#pragma thumb on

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

static inline Entry_02005810 *Find_02005810(Table_02005810 *o, Hash_02005810 key)
{
    s32 n;
    s32 i;
    if (key.v == (u32)-1) {
        return NULL;
    }
    n = o->n;
    for (i = 0; i < n; i++) {
        Entry_02005810 *e = &o->tab[i];
        if (e->key.v == key.v) {
            return e;
        }
    }
    return NULL;
}

void ResourceManager_LoadPackage(Table_02005810 *o, Hash_02005810 key, const char *src)
{
    char buf[0x100];
    File_02005810 file;
    Parser_02005810 p;
    const char *s;
    Hash_02005810 k;
    Entry_02005810 *e;
    s32 i;
    u8 was;

    k = key;
    e = Find_02005810(o, k);
    if (e != NULL) {
        e->refs++;
        return;
    }
    e = &o->tab[o->n];
    o->n++;
    e->key = k;
    e->count = 0;
    e->items = NULL;
    e->refs = 1;
    was = gHeapUseTemp;
    if (!was) {
        gHeapUseTemp = 1;
    }
    FileReader_ctor(&p);
    FileReader_LoadByPath(&p, src, 1, 0);
    if (!was) {
        gHeapUseTemp = 0;
    }
    s = p.text;
    while (GetTok_02005810(&s, buf)) {
        e->count++;
        GetTok_02005810(&s, buf);
    }
    i = 0;
    e->items = __cxa_vec_new(e->count, sizeof(Item_02005810), 0, ResourceItem_ctor, 0);
    s = p.text;
    while (GetTok_02005810(&s, buf)) {
        {
            Item_02005810 *items = e->items;
            items[i].hash = NameHash_FromString(&items[i], buf);
        }
        e->items[i].group.v = key.v;
        GetTok_02005810(&s, buf);
        e->items[i].f18 = 0;
        e->items[i].f8 = 0;
        FS_InitFile(&file);
        if (FS_ConvertPathToFileID(&e->items[i].id, buf) && FS_OpenFileFast(&file, e->items[i].id)) {
            e->items[i].len = FS_GetLength(&file);
            FS_CloseFile(&file);
        } else {
            e->items[i].len = -1;
            for (;;) {
            }
        }
        i++;
    }
    FileReader_FreeData(&p);
    FileReader_dtor(&p);
}

#pragma thumb reset
