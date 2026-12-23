// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w1/handle.h>

struct Params_02034340 {
    u8 f0[0x24];
};

struct Ent_02034340 {
    u32 key;
    Params_02034340 p;
};

struct UnkStruct_02034340 {
    s32 f0;
    s32 count;
    u8 pad8[4];
    Ent_02034340 *entries;
};

extern "C" {
extern void *data_027e0060;
extern char data_021071a4[];
u32 NameHash_FromString(UnkStruct_Handle4 *h, const char *s);
void *EntityManager_CreateEntity(void *g, UnkStruct_Handle4 h, UnkStruct_Handle4 n, Params_02034340 *p);
}

static inline UnkStruct_Handle4 Hash(const char *s) {
    UnkStruct_Handle4 h;
    h.v = NameHash_FromString(&h, s);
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
extern "C" void TrackTable_LoadTrack(UnkStruct_02034340 *t, u16 a, u16 b)
{
    u32 key = (a << 16) | b;
    s32 idx = Find(t, *(UnkStruct_Handle4*)&key);
    Ent_02034340 *e;
    t->f0 = idx;
    e = &t->entries[idx];
    {
        UnkStruct_Handle4 n = None();
        EntityManager_CreateEntity(data_027e0060, Hash(data_021071a4), n, &e->p);
    }
}
#pragma thumb reset
