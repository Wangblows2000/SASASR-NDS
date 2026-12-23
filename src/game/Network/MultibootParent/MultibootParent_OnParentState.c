#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 data[0x16];
    u8 mac[6];
    u16 aid;
} UnkEnt_02040a98;

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
    UnkEnt_02040a98 ents[1];
} UnkStruct_02040a98;

typedef struct {
    u16 f0;
    u8 pad2[8];
    u8 macA;
    u8 macB;
    u8 macC;
    u8 macD;
    u8 macE;
    u8 macF;
} UnkArg_02040a98;

typedef struct {
    UnkStruct_02040a98 base;
    u8 pad[0x2c - 0xe - sizeof(UnkEnt_02040a98)];
} UnkDummy_02040a98;

#define P_F2C(p) (*(void **)((u8 *)(p) + 0x2c))
#define P_F30(p) (*(void **)((u8 *)(p) + 0x30))
#define P_F34(p) (*(void **)((u8 *)(p) + 0x34))

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
s32 MultibootParent_GetChildState(UnkStruct_02040a98 *p, u32 aid);
void MB_EndToIdle(void);
void MB_DisconnectChild(u16 aid);
s32 MB_CommResponseRequest(u16 aid, s32 mode);
void *MB_CommGetChildUser(u16 aid);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void OS_Terminate(void);
void Heap_Free(s32 a, void *p);
void NetHeap_Free(void *a, void *b);

static inline void ClearAll_02040a98(UnkStruct_02040a98 *p, s32 nb) {
    u16 m = nb;
    u32 e = OS_DisableInterrupts();
    p->f2 &= m;
    p->f4 &= m;
    p->f6 &= m;
    p->f8 &= m;
    p->fa &= m;
    p->fc &= m;
    OS_RestoreInterrupts(e);
}

static inline void Free_02040a98(void **q) {
    if (*q != NULL) {
        Heap_Free(3, *q);
        *q = NULL;
    }
}

void MultibootParent_OnParentState(UnkStruct_02040a98 *p, u16 aid, u32 event, UnkArg_02040a98 *arg) {
    switch (event) {
    case 2:
        if (p->f0 == 2) {
            u32 e = OS_DisableInterrupts();
            p->f2 |= (u16)(1 << aid);
            OS_RestoreInterrupts(e);
            p->ents[aid - 1].mac[0] = arg->macA;
            p->ents[aid - 1].mac[1] = arg->macB;
            p->ents[aid - 1].mac[2] = arg->macC;
            p->ents[aid - 1].mac[3] = arg->macD;
            p->ents[aid - 1].mac[4] = arg->macE;
            p->ents[aid - 1].mac[5] = arg->macF;
            p->ents[aid - 1].aid = aid;
        }
        break;
    case 3:
        if (MultibootParent_GetChildState(p, aid) == 6) {
            break;
        }
        ClearAll_02040a98(p, ~(1 << aid));
        if (p->f0 == 4 && p->f2 == p->fc) {
            MB_EndToIdle();
        }
        break;
    case 10:
        if (p->f0 != 2) {
            if (MB_CommResponseRequest(aid, 0) == 0) {
                ClearAll_02040a98(p, ~(1 << aid));
                MB_DisconnectChild(aid);
            } else {
                u32 e = OS_DisableInterrupts();
                s32 m = ~(1 << aid);
                p->f4 &= (u16)m;
                p->f2 &= (u16)m;
                OS_RestoreInterrupts(e);
            }
        } else {
            s32 bit = 1 << aid;
            void *s;
            p->f4 |= (u16)bit;
            if (MB_CommResponseRequest(aid, 1) == 0) {
                ClearAll_02040a98(p, ~bit);
                MB_DisconnectChild(aid);
            }
            s = MB_CommGetChildUser(aid);
            if (s != NULL) {
                MI_CpuCopy8(s, p->ents[aid - 1].data, 0x16);
            }
        }
        break;
    case 14: {
        s32 nbit;
        s32 bit = 1 << aid;
        nbit = ~bit;
        p->f4 &= (u16)nbit;
        p->f6 |= (u16)bit;
        if (MB_CommResponseRequest(aid, 2) == 0) {
            ClearAll_02040a98(p, nbit);
            MB_DisconnectChild(aid);
        } else {
            u32 e = OS_DisableInterrupts();
            p->f6 &= (u16)nbit;
            p->f8 |= (u16)bit;
            OS_RestoreInterrupts(e);
        }
        break;
    }
    case 7: {
        s32 bit = 1 << aid;
        p->f8 &= (u16)~bit;
        p->fa |= (u16)bit;
        break;
    }
    case 9: {
        s32 bit = 1 << aid;
        p->fa &= (u16)~bit;
        p->fc |= (u16)bit;
        if (p->f0 == 4 && p->f2 == p->fc) {
            MB_EndToIdle();
        }
        break;
    }
    case 12:
        p->f0 = (p->f0 == 4) ? 5 : 0;
        if (P_F30(p) != NULL) {
            Free_02040a98(&P_F30(p));
        }
        if (P_F2C(p) != NULL) {
            NetHeap_Free(P_F34(p), P_F2C(p));
            P_F2C(p) = NULL;
        }
        break;
    case 13:
        switch (arg->f0) {
        case 1:
        case 2:
        case 9:
            p->f0 = 7;
            break;
        case 8:
            break;
        }
        break;
    case 1:
    case 4:
    case 5:
    case 6:
    case 8:
    case 11:
        break;
    default:
        OS_Terminate();
        break;
    }
}

#pragma thumb reset
