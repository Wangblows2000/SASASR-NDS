// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Track/TrackTable.h"
#include "engine/Core/NameHash.h"
#include "game/Entities/EntityManager.h"
#include "game/Race/Race.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/std/std_string.h"
#include "libs/Runtime/cplus/exception_support.h"

typedef struct Entry_02034240 Entry_02034240;
typedef struct Hash_020344d8 Hash_020344d8;
typedef struct Ref_020344d8 Ref_020344d8;

struct Hash_020344d8 {
    u32 v;
};

struct Ref_020344d8 {
    u32 a;
    u32 b;
};

struct Entry_02034240 {
    u8 pad0[0x10];
    u32 len;
    char name[0x80];
};

extern "C" void *_Znam(u32 size);

#pragma thumb on

TrackInfo *TrackInfo_ctor(TrackInfo *p, const char *name, s32 a, s32 b, s32 c, u8 d)
{
    p->theme = a;
    p->difficulty = b;
    p->trackIndex = c;
    p->isArena = d;
    STD_CopyString(p->name, name);
    return p;
}

struct Rec_02033e9c_TrackTable_ctor;
struct Rec_02033e9c_TrackTable_ctor { u8 data[0x24]; Rec_02033e9c_TrackTable_ctor(const char *n, s32 a, s32 b, s32 c, s32 d) { TrackInfo_ctor((TrackInfo *)this, n, a, b, c, d); } };
TrackTable *TrackTable_ctor(TrackTable *o) {
    o->current = -1;
    TrackInfoMap_ctor(((u8 *)&o->infos), 0x20);
    TrackNameMap_ctor(((u8 *)&o->names), 0x20);
    TrackTable_ScanTrackFolders(o);
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107050, 0, 1, 0, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_0210705c, 0, 2, 1, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107068, 0, 0, 2, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107074, 4, 1, 3, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107080, 4, 0, 4, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107088, 4, 2, 5, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107090, 5, 0, 6, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107098, 5, 1, 7, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_021070a4, 5, 2, 8, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_021070ac, 2, 0, 9, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_021070b8, 2, 1, 10, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_021070c4, 2, 2, 11, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_021070d0, 1, 0, 12, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_021070d8, 1, 1, 13, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_021070e4, 1, 2, 14, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_021070ec, 7, 0, 15, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_021070f8, 7, 1, 16, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107104, 7, 2, 17, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107110, 6, 0, 18, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_0210711c, 6, 1, 19, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107128, 6, 2, 20, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107134, 3, 0, 21, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107140, 3, 1, 22, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_0210714c, 3, 2, 23, 0));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107158, 8, 0, -1, 1));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107168, 10, 0, -1, 1));
    ((void (*)(TrackTable *, const Rec_02033e9c_TrackTable_ctor &))TrackTable_AddTrack)(o, Rec_02033e9c_TrackTable_ctor(data_02107174, 9, 0, -1, 1));
    return o;
}

s32 TrackInfoMap_ctor(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)p0 = 0;
    s32 t0 = (s32)__cxa_vec_new(*(u32 *)((u8 *)p0 + 0x4), 0x28, 0, (ArrCtor)(u32)TrackInfoMapEntry_ctor, 0);
    *(u32 *)((u8 *)p0 + 0x8) = t0;
    return (s32)p0;
}

s32 TrackNameMap_ctor(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p0 + 0x4) = p1;
    *(u32 *)p0 = 0;
    s32 t0 = (s32)__cxa_vec_new(*(u32 *)((u8 *)p0 + 0x4), 0xc, 0, (ArrCtor)(u32)TrackNameMapEntry_ctor, 0);
    *(u32 *)((u8 *)p0 + 0x8) = t0;
    return (s32)p0;
}

void TrackTable_ScanTrackFolders(TrackTable *self)
{
    FSFile dir;
    Entry_02034240 ent;
    s32 i;

    self->folderCount = 0;
    FS_InitFile((UnkStruct_020cb280 *)&dir);
    FS_FindDir((s32)&dir, (s32)data_02107188);
    while (FS_ReadDir(&dir, &ent)) {
        self->folderCount++;
    }
    FS_RewindDir(&dir);
    self->folderNames = (char **)_Znam(self->folderCount * 4);
    i = 0;
    while (FS_ReadDir(&dir, &ent)) {
        self->folderNames[i] = (char *)_Znam(ent.len + 1);
        STD_CopyString(self->folderNames[i], ent.name);
        i++;
    }
    for (i = 0; i < self->folderCount; i++) {
        if (i > 0 && STD_CompareString((const u8 *)self->folderNames[i], (const u8 *)data_02107190) == 0) {
            char *t = self->folderNames[i];
            self->folderNames[i] = self->folderNames[0];
            self->folderNames[0] = t;
            break;
        }
    }
    {
        const char *name = data_0210719c;
        for (i = 0; i < self->folderCount; i++) {
            if (STD_CompareString((const u8 *)self->folderNames[i], (const u8 *)name) == 0) {
                s32 last = self->folderCount - 1;
                self->folderNames[i] = self->folderNames[last];
                self->folderCount--;
                return;
            }
        }
    }
}

#pragma thumb reset

static inline UnkStruct_Handle4 Hash(const char *s) {
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, (const s8 *)s);
    return h;
}

static inline UnkStruct_Handle4 None(void) {
    UnkStruct_Handle4 h;
    h.v = -1;
    return h;
}

static inline BOOL Search(UnkStruct_02034340 *table, UnkStruct_Handle4 key, s32 *outIdx) {
    s32 hi;
    s32 lo;
    s32 mid;
    if (table->count == 0) {
        *outIdx = 0;
    } else {
        hi = table->count - 1;
        lo = 0;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (key.v > table->entries[mid].key) {
                lo = mid + 1;
            } else if (key.v < table->entries[mid].key) {
                hi = mid - 1;
            } else {
                *outIdx = mid;
                return TRUE;
            }
        }
        *outIdx = lo;
    }
    return FALSE;
}

static inline s32 Find(UnkStruct_02034340 *table, UnkStruct_Handle4 key) {
    s32 idx;
    if (!Search(table, key, &idx)) {
        return -1;
    }
    return idx;
}

#pragma thumb on
extern "C" void *TrackTable_LoadTrack(UnkStruct_02034340 *t, u16 a, u16 b)
{
    u32 key = (a << 16) | b;
    s32 idx = Find(t, *(UnkStruct_Handle4*)&key);
    Ent_02034340 *e;
    t->f0 = idx;
    e = &t->entries[idx];
    {
        UnkStruct_Handle4 n = None();
        return ((void * (*)(void *, UnkStruct_Handle4, UnkStruct_Handle4, Params_02034340 *))EntityManager_CreateEntity)(data_027e0060, Hash(data_021071a4), n, &e->p);
    }
}
#pragma thumb reset

struct HashH : UnkStruct_Handle4 { HashH(const char *s) { v = NameHash_FromString(this, (const s8 *)s); } };
#define Hash_TrackTable_LoadTrackByName(s) HashH(s)

/* *(u32 *)&key (not key.v) puts the hoisted key in r3 and the table in r2. */
static inline BOOL Search12(Obj_020343c8 *t, const UnkStruct_Handle4 &key, u32 *outIdx) {
    s32 hi;
    s32 lo;
    s32 mid;
    if (t->n12 == 0) {
        *outIdx = 0;
    } else {
        hi = t->n12 - 1;
        lo = 0;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (*(u32 *)&key > t->tab12[mid].key) {
                lo = mid + 1;
            } else if (*(u32 *)&key < t->tab12[mid].key) {
                hi = mid - 1;
            } else {
                *outIdx = mid;
                return TRUE;
            }
        }
        *outIdx = lo;
    }
    return FALSE;
}

static inline s32 Find12(Obj_020343c8 *t, const UnkStruct_Handle4 &key, s32 &idx) {
    if (!Search12(t, key, (u32 *)&idx)) {
        return -1;
    }
    return idx;
}

static inline BOOL Search28(Obj_020343c8 *t, u32 key, u32 *outIdx) {
    s32 lo;
    s32 hi;
    s32 mid;
    if (t->n28 == 0) {
        *outIdx = 0;
    } else {
        hi = t->n28 - 1;
        lo = 0;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (key > t->tab28[mid].key) {
                lo = mid + 1;
            } else if (key < t->tab28[mid].key) {
                hi = mid - 1;
            } else {
                *outIdx = mid;
                return TRUE;
            }
        }
        *outIdx = lo;
    }
    return FALSE;
}

static inline s32 Find28(Obj_020343c8 *t, u32 key) {
    s32 idx;
    if (!Search28(t, key, (u32 *)&idx)) {
        return -1;
    }
    return idx;
}

#pragma thumb on
#pragma optimization_level 3
extern "C" void *TrackTable_LoadTrackByName(Obj_020343c8 *o, const char *name) {
    UnkStruct_Handle4 h;
    s32 tmp;
    s32 idx;
    s32 idx2;
    Ent12_020343c8 *e;
    Ent28_020343c8 *f;
    NameHash_FromStringNoCase((u32 *)&h, (const s8 *)name);
    idx = Find12(o, h, tmp);
    if (idx == -1) {
        /* bound by reference so its pool load is scheduled ahead of the store */
        const char *const &type = data_021071a4;
        o->cur = 0;
        return ((void * (*)(void *, UnkStruct_Handle4, UnkStruct_Handle4, void *))EntityManager_CreateEntity)(data_027e0060, Hash_TrackTable_LoadTrackByName(type), None(), (void *)name);
    }
    e = &o->tab12[idx];
    idx2 = Find28(o, e->f8 | (e->f4 << 16));
    o->cur = idx2;
    f = &o->tab28[idx2];
    return ((void * (*)(void *, UnkStruct_Handle4, UnkStruct_Handle4, void *))EntityManager_CreateEntity)(data_027e0060, Hash_TrackTable_LoadTrackByName(data_021071a4), None(), f->f4);
}
#pragma thumb reset
#pragma optimization_level reset

#pragma thumb on

template <class V> struct Ent_020344d8 {
    Hash_020344d8 key;
    V val;
    Ent_020344d8() {}
    Ent_020344d8 &operator=(const Ent_020344d8 &o) { key = o.key; val = o.val; return *this; }
};

struct Ref2_020344d8 : Ref_020344d8 {
    Ref2_020344d8() {}
    Ref2_020344d8(u32 x, u32 y) { a = x; b = y; }
    Ref2_020344d8 &operator=(const Ref2_020344d8 &o) { a = o.a; b = o.b; return *this; }
};

template <class V> struct Map_020344d8 {
    s32 n;
    u32 cap;
    Ent_020344d8<V> *tab;
    BOOL Search(Hash_020344d8 key, s32 *outIdx) {
        s32 hi;
        s32 lo;
        s32 mid;
        if (n == 0) {
            *outIdx = 0;
        } else {
            hi = n - 1;
            lo = 0;
            while (lo <= hi) {
                mid = (lo + hi) / 2;
                if (key.v > tab[mid].key.v) {
                    lo = mid + 1;
                } else if (key.v < tab[mid].key.v) {
                    hi = mid - 1;
                } else {
                    *outIdx = mid;
                    return TRUE;
                }
            }
            *outIdx = lo;
        }
        return FALSE;
    }

    void Insert(Hash_020344d8 key, const V &val) {
        s32 ix;
        Search(key, &ix);
        int idx = ix;
        s32 i;
        Ent_020344d8<V> e;
        e.key.v = key.v;
        e.val = val;
        n++;
        for (i = n - 1; i > idx; i--) {
            tab[i] = tab[(u32)(i - 1)];
        }
        tab[idx] = e;
    }
};

// Same map; the locals of this instance are declared in another order (register allocation).
template <class V> struct MapA_020344d8 {
    s32 n;
    u32 cap;
    Ent_020344d8<V> *tab;
    BOOL Search(Hash_020344d8 key, s32 *outIdx) {
        s32 lo;
        s32 mid;
        s32 hi;
        if (n == 0) {
            *outIdx = 0;
        } else {
            hi = n - 1;
            lo = 0;
            while (lo <= hi) {
                mid = (lo + hi) / 2;
                if (key.v > tab[mid].key.v) {
                    lo = mid + 1;
                } else if (key.v < tab[mid].key.v) {
                    hi = mid - 1;
                } else {
                    *outIdx = mid;
                    return TRUE;
                }
            }
            *outIdx = lo;
        }
        return FALSE;
    }

    void Insert(Hash_020344d8 key, const V &val) {
        int i;
        s32 ix;
        Search(key, &ix);
        int idx = ix;
        Ent_020344d8<V> e;
        e.key.v = key.v;
        e.val = val;
        n++;
        for (i = n - 1; i > idx; i--) {
            tab[i] = tab[(u32)(i - 1)];
        }
        tab[idx] = e;
    }
};

struct Tbl_020344d8_TrackTable_AddTrack {
    u32 f0;
    Map_020344d8<TrackInfo> m2;
    MapA_020344d8<Ref2_020344d8> m1;
};

static inline Hash_020344d8 MkHash(const s8 *s) {
    Hash_020344d8 h;
    NameHash_FromStringNoCase((u32 *)&h, s);
    return h;
}

extern "C" void TrackTable_AddTrack(Tbl_020344d8_TrackTable_AddTrack *t, const TrackInfo *r) {
    t->m1.Insert(MkHash((const s8 *)r->name), Ref2_020344d8(r->theme, r->difficulty));
    // The key halves are read back through u32 pointers, which keeps their stack slots.
    s32 hi = r->theme << 16;
    s32 lo = r->difficulty;
    u32 k2 = *(u32 *)&hi | *(u32 *)&lo;
    t->m2.Insert(*(Hash_020344d8 *)&k2, *r);
}

void TrackInfoMapEntry_ctor(u8 *p0) {
    *(u32 *)p0 = -1;
}

void TrackNameMapEntry_ctor(u8 *p0) {
    *(u32 *)p0 = -1;
}

#pragma thumb reset

