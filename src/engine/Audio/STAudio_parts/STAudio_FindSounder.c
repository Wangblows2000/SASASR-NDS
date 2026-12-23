// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
// bss: 0x02118b74-0x02118ba8
#include <nitro/types.h>
#include "engine/Audio/STAudio.h"
#include "engine/Audio/iSAL1_AudioManager.h"
#include "engine/Audio/iSAL1_Item.h"
#include "engine/Audio/iSAL2_Sounder.h"

typedef struct UnkStruct_0210a3b4 UnkStruct_0210a3b4;

struct UnkStruct_0210a3b4 {
    u8 pad0[8];
    u32 lastKey;                /* 0x08 */
};

#pragma thumb on

extern "C" {
/*
 * The rest of the original file reaches all of these through sOwnsSramMemory, so they must stay
 * together: gen_data.py lays them out.
 */
extern UnkStruct_02118b74_STAudio_FindSounder sOwnsSramMemory;
extern u32 sSramMemory;
extern u32 sSramMemorySize;
extern u32 sDataMemory;
extern u32 sDataMemorySize;
extern iSAL1_Item *sLastSounder;   /* last object returned */
extern void *sSoundManager;        /* manager */
extern u8 sSounderCacheDtorNode[0xc];     /* destructor list node of sSounderCache */
extern SounderCache sSounderCache;

}

static inline BOOL Find_0205e33c(SounderCache *m, u32 key, s32 *out) {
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

static inline s32 IndexOf_0205e33c(SounderCache *m, u32 key) {
    s32 idx;
    if (Find_0205e33c(m, key, (s32 *)&idx)) return idx;
    return -1;
}
static inline s32 LowerBound_0205e33c(SounderCache *m, u32 key) {
    s32 pos;
    Find_0205e33c(m, key, (s32 *)&pos);
    return pos;
}
static inline void InsertAt(SounderCache *m, s32 pos, u32 key, iSAL1_Item *obj) {
    SounderCacheEntry e;
    s32 i;
    e.key = key;
    e.sounder = (iSAL2_Sounder *)obj;
    m->count++;
    for (i = m->count - 1; i > pos; i--) {
        m->entries[i] = m->entries[i - 1];
    }
    SounderCacheEntry *d = &m->entries[pos];
    d->key = ((volatile SounderCacheEntry *)&e)->key;
    d->sounder = ((volatile SounderCacheEntry *)&e)->sounder;
}
static inline void Insert_0205e33c(SounderCache *m, u32 key, iSAL1_Item *obj) {
    u32 k;
    s32 pos;
    *(u32 *)&k = key;
    pos = LowerBound_0205e33c(m, k);
    InsertAt(m, pos, key, obj);
}

extern "C" iSAL1_Item *STAudio_FindSounder(u32 key) {
    s32 idx;
    iSAL1_Item *obj;
    if (key == (u32)-1) return 0;
    if (key == (*(UnkStruct_0210a3b4 *)&gAudioSramAlign).lastKey && sLastSounder != 0) return sLastSounder;
    idx = IndexOf_0205e33c(&sSounderCache, key);
    if (idx != -1) {
        (*(UnkStruct_0210a3b4 *)&gAudioSramAlign).lastKey = key;
        SounderCacheEntry *d = &sSounderCache.entries[idx];
        sLastSounder = (iSAL1_Item *)d->sounder;
        return (iSAL1_Item *)d->sounder;
    }
    *(iSAL1_Item **)&obj = ((iSAL1_Item * (*)(void *, u32))iSAL1_AudioManager_FindSceneItem)(sSoundManager, key);
    if (obj != 0 && (gSounderTypeId == iSAL1_Item_GetTypeId((u8 *)obj) || gSounderGroupTypeId == iSAL1_Item_GetTypeId((u8 *)obj))) {
        (*(UnkStruct_0210a3b4 *)&gAudioSramAlign).lastKey = key;
        sLastSounder = obj;
        u32 k;
        *(u32 *)&k = key;
        iSAL1_Item *o;
        *(iSAL1_Item **)&o = obj;
        Insert_0205e33c(&sSounderCache, k, o);
        return sLastSounder;
    }
    return 0;
}

#pragma thumb reset
