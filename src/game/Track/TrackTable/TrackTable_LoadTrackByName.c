// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w1/handle.h>

typedef struct { u32 key; u32 f4; u32 f8; } Ent12_020343c8;
typedef struct { u32 key; u8 f4[0x24]; } Ent28_020343c8;
typedef struct {
    s32 cur;
    u32 n28;
    u8 pad8[4];
    Ent28_020343c8 *tab28;
    u32 n12;
    u8 pad14[4];
    Ent12_020343c8 *tab12;
} Obj_020343c8;

extern "C" {
extern char data_021071a4[]; /* "Track" */
extern void *data_027e0060;
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
void NameHash_FromStringNoCase(UnkStruct_Handle4 *h, const char *s);
void *EntityManager_CreateEntity(void *g, UnkStruct_Handle4 h, UnkStruct_Handle4 n, void *b);
}

struct HashH : UnkStruct_Handle4 { HashH(const char *s) { v = NameHash_FromString(this, s); } };
#define Hash(s) HashH(s)

static inline UnkStruct_Handle4 None(void) {
    UnkStruct_Handle4 h;
    h.v = -1;
    return h;
}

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
    NameHash_FromStringNoCase(&h, name);
    idx = Find12(o, h, tmp);
    if (idx == -1) {
        /* bound by reference so its pool load is scheduled ahead of the store */
        const char *const &type = data_021071a4;
        o->cur = 0;
        return EntityManager_CreateEntity(data_027e0060, Hash(type), None(), (void *)name);
    }
    e = &o->tab12[idx];
    idx2 = Find28(o, e->f8 | (e->f4 << 16));
    o->cur = idx2;
    f = &o->tab28[idx2];
    return EntityManager_CreateEntity(data_027e0060, Hash(data_021071a4), None(), f->f4);
}
#pragma thumb reset
