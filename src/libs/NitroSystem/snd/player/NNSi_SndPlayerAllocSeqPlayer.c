#include <nitro/types.h>

#pragma thumb on

typedef struct UnkPlayer_020c699c {
    void *handle;
    u8 pad4[0x3d - 4];
    u8 prio;
} UnkPlayer_020c699c;

typedef struct {
    u8 pad0[8];
    u16 count;
    u8 pada[0x18 - 0xa];
    u32 max;
    u8 pad1c[0x24 - 0x1c];
} UnkHeapList_020c699c;

extern UnkHeapList_020c699c sPlayer[];

void NNS_SndHandleReleaseSeq(UnkPlayer_020c699c **handle);
UnkPlayer_020c699c *NNS_FndGetNextListObject(void *list, void *obj);
void ForceStopSeq(UnkPlayer_020c699c *p);
UnkPlayer_020c699c *AllocSeqPlayer(int prio);
void InsertPlayerList(UnkHeapList_020c699c *h, UnkPlayer_020c699c *p);

UnkPlayer_020c699c *NNSi_SndPlayerAllocSeqPlayer(UnkPlayer_020c699c **handle, int idx, int prio) {
    UnkHeapList_020c699c *h = &sPlayer[idx];
    UnkPlayer_020c699c *p;
    if (*handle != NULL) {
        NNS_SndHandleReleaseSeq(handle);
    }
    if (h->count >= h->max) {
        p = NNS_FndGetNextListObject(h, NULL);
        if (p == NULL) {
            return NULL;
        }
        if (prio < p->prio) {
            return NULL;
        }
        ForceStopSeq(p);
    }
    p = AllocSeqPlayer(prio);
    if (p == NULL) {
        return NULL;
    }
    InsertPlayerList(h, p);
    p->handle = handle;
    *handle = p;
    return p;
}

#pragma thumb reset
