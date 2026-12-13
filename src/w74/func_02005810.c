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

extern u8 data_02114f5d;

void func_0200531c(Parser_02005810 *p);
void func_020057cc(Parser_02005810 *p, const char *s, s32 a, s32 b);
void func_02005650(Parser_02005810 *p);
void func_02005334(Parser_02005810 *p);
void func_02005aa0(void *p);
void *func_020ea474(s32 n, u32 size, s32 a, void (*ctor)(void *), s32 b);
u32 func_0203b000(Item_02005810 *h, const char *s);
void func_020cb280(File_02005810 *f);
BOOL func_020cb2cc(FileId_02005810 *id, const char *path);
BOOL func_020cb33c(File_02005810 *f, FileId_02005810 id);
s32 func_020cb628(File_02005810 *f);
void func_020cb3b8(File_02005810 *f);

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

void func_02005810(Table_02005810 *o, Hash_02005810 key, const char *src)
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
    was = data_02114f5d;
    if (!was) {
        data_02114f5d = 1;
    }
    func_0200531c(&p);
    func_020057cc(&p, src, 1, 0);
    if (!was) {
        data_02114f5d = 0;
    }
    s = p.text;
    while (GetTok_02005810(&s, buf)) {
        e->count++;
        GetTok_02005810(&s, buf);
    }
    i = 0;
    e->items = func_020ea474(e->count, sizeof(Item_02005810), 0, func_02005aa0, 0);
    s = p.text;
    while (GetTok_02005810(&s, buf)) {
        {
            Item_02005810 *items = e->items;
            items[i].hash = func_0203b000(&items[i], buf);
        }
        e->items[i].group.v = key.v;
        GetTok_02005810(&s, buf);
        e->items[i].f18 = 0;
        e->items[i].f8 = 0;
        func_020cb280(&file);
        if (func_020cb2cc(&e->items[i].id, buf) && func_020cb33c(&file, e->items[i].id)) {
            e->items[i].len = func_020cb628(&file);
            func_020cb3b8(&file);
        } else {
            e->items[i].len = -1;
            for (;;) {
            }
        }
        i++;
    }
    func_02005650(&p);
    func_02005334(&p);
}

#pragma thumb reset
