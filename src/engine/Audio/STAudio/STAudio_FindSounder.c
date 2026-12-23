// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x02118b74-0x02118ba8
#include <nitro/types.h>

#pragma thumb on

struct UnkObj_0205e33c;

struct UnkEntry_0205e33c {
    u32 key;
    UnkObj_0205e33c *obj;
};

struct UnkMap_0205e33c {
    s32 count;
    s32 cap;
    UnkEntry_0205e33c *entries;
};

struct UnkStruct_02118b74 {
    u8 f0;
    s8 f1;
    u8 f2;
};

struct UnkStruct_0210a3b4 {
    u8 pad0[8];
    u32 lastKey;                /* 0x08 */
};

extern "C" {
/*
 * All statics of the original file share one .bss base register, so they are defined here.
 * CodeWarrior sorts them by size; the definition order below gives the original addresses.
 */
UnkStruct_02118b74 sOwnsSramMemory;
u32 sSramMemory;
u32 sSramMemorySize;
u32 sDataMemory;
u32 sDataMemorySize;
UnkObj_0205e33c *sLastSounder;   /* last object returned */
void *sSoundManager;              /* manager */
u8 sSounderCacheDtorNode[0xc];            /* destructor list node of sSounderCache */
UnkMap_0205e33c sSounderCache;
extern UnkStruct_0210a3b4 gAudioSramAlign;
extern u32 gSounderTypeId;
extern u32 gSounderGroupTypeId;

UnkObj_0205e33c *iSAL1_AudioManager_FindSceneItem(void *mgr, u32 key);
u32 iSAL1_Item_GetTypeId(UnkObj_0205e33c *o);
}

static inline BOOL Find_0205e33c(UnkMap_0205e33c *m, u32 key, s32 *out) {
    s32 hi, lo, mid;
    if (m->count == 0) {
        *out = 0;
    } else {
        hi = m->count - 1;
        lo = 0;
        while (lo <= hi) {
            mid = (lo + hi) / 2;
            if (key > m->entries[mid].key) {
                lo = mid + 1;
            } else if (key < m->entries[mid].key) {
                hi = mid - 1;
            } else {
                *out = mid;
                return TRUE;
            }
        }
        *out = lo;
    }
    return FALSE;
}

static inline s32 IndexOf_0205e33c(UnkMap_0205e33c *m, u32 key) {
    s32 idx;
    if (Find_0205e33c(m, key, (s32 *)&idx)) return idx;
    return -1;
}
static inline s32 LowerBound_0205e33c(UnkMap_0205e33c *m, u32 key) {
    s32 pos;
    Find_0205e33c(m, key, (s32 *)&pos);
    return pos;
}
static inline void InsertAt(UnkMap_0205e33c *m, s32 pos, u32 key, UnkObj_0205e33c *obj) {
    UnkEntry_0205e33c e;
    s32 i;
    e.key = key;
    e.obj = obj;
    m->count++;
    for (i = m->count - 1; i > pos; i--) {
        m->entries[i] = m->entries[i - 1];
    }
    UnkEntry_0205e33c *d = &m->entries[pos];
    d->key = ((volatile UnkEntry_0205e33c *)&e)->key;
    d->obj = ((volatile UnkEntry_0205e33c *)&e)->obj;
}
static inline void Insert_0205e33c(UnkMap_0205e33c *m, u32 key, UnkObj_0205e33c *obj) {
    u32 k;
    s32 pos;
    *(u32 *)&k = key;
    pos = LowerBound_0205e33c(m, k);
    InsertAt(m, pos, key, obj);
}

extern "C" UnkObj_0205e33c *STAudio_FindSounder(u32 key) {
    s32 idx;
    UnkObj_0205e33c *obj;
    if (key == (u32)-1) return 0;
    if (key == gAudioSramAlign.lastKey && sLastSounder != 0) return sLastSounder;
    idx = IndexOf_0205e33c(&sSounderCache, key);
    if (idx != -1) {
        gAudioSramAlign.lastKey = key;
        UnkEntry_0205e33c *d = &sSounderCache.entries[idx];
        sLastSounder = d->obj;
        return d->obj;
    }
    *(UnkObj_0205e33c **)&obj = iSAL1_AudioManager_FindSceneItem(sSoundManager, key);
    if (obj != 0 && (gSounderTypeId == iSAL1_Item_GetTypeId(obj) || gSounderGroupTypeId == iSAL1_Item_GetTypeId(obj))) {
        gAudioSramAlign.lastKey = key;
        sLastSounder = obj;
        u32 k;
        *(u32 *)&k = key;
        UnkObj_0205e33c *o;
        *(UnkObj_0205e33c **)&o = obj;
        Insert_0205e33c(&sSounderCache, k, o);
        return sLastSounder;
    }
    return 0;
}

#pragma thumb reset
