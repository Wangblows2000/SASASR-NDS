#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u16 unkC;
    u16 unkE;
    u8 pad10[6];
    u8 unk16;
    u8 unk17;
    u8 pad18[0xc];
    u32 unk24;
} UnkEnt_02097410;

u8 *DWCi_GetMatchCnt(void);
BOOL DWCi_IsNewNodeInfoValid(void);
BOOL DWCi_IsFullmeshTopology(void);
s32 DWCi_NodeInfoList_GetCount(void);
UnkEnt_02097410 *DWCi_NodeInfoList_GetByIndex(s32);
void *DWC_Alloc(u32, u32);
void DWC_Free(u32, void *, u32);
void DWCi_SendReliable(s32, s32, void *, u32);
u64 OS_GetTick(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))

void DWCi_SendMatchSynPacket(s32 a, u8 b) {
    u32 buf[2];
    u32 size = 4;
    u32 *p = buf;
    UnkEnt_02097410 *e;
    s32 n;
    u8 i;
    s32 j;
    u64 t;

    switch (b) {
    case 2:
        if (DWCi_IsNewNodeInfoValid() && a == F8(0x56a)) {
            *p = 1;
            break;
        }
        size = 0x1c;
        p = DWC_Alloc(4, 0x1c);
        if (p == NULL) {
            return;
        }
        p[0] = 0;
        e = (UnkEnt_02097410 *)(DWCi_GetMatchCnt() + 0x554);
        p[1] = ((e->unk17 << 16) & 0xffff0000) | e->unk16;
        p[2] = e->unk0;
        p[3] = e->unk4;
        p[4] = e->unk8;
        p[5] = ((e->unkC << 16) & 0xffff0000) | e->unkE;
        p[6] = e->unk24;
        break;
    case 3:
        ((u8 *)p)[0] = *(u16 *)(DWCi_GetMatchCnt() + 0x630);
        ((u8 *)p)[1] = *(u16 *)(DWCi_GetMatchCnt() + 0x630) >> 8;
        break;
    case 4:
        if (DWCi_IsNewNodeInfoValid() && a == F8(0x56a)) {
            if (DWCi_IsFullmeshTopology()) {
                n = 0;
            } else {
                n = DWCi_NodeInfoList_GetCount() - 1;
            }
            if (n == 0) {
                ((u8 *)p)[0] = 0;
                ((u8 *)p)[1] = 0;
                ((u8 *)p)[2] = 0;
                ((u8 *)p)[3] = 0;
                p[1] = F32(0x7c8);
                size = 8;
                break;
            }
            size = n * 0x18;
            size += 8;
            p = DWC_Alloc(4, size);
            if (p == NULL) {
                return;
            }
            p[0] = n;
            j = 1;
            for (i = 0; i < n; i++) {
                e = DWCi_NodeInfoList_GetByIndex(i + 1);
                p[(u32)j++] = ((e->unk17 << 16) & 0xffff0000) | e->unk16;
                p[(u32)j++] = e->unk0;
                p[(u32)j++] = e->unk4;
                p[(u32)j++] = e->unk8;
                p[(u32)j++] = ((e->unkC << 16) & 0xffff0000) | e->unkE;
                p[(u32)j++] = e->unk24;
            }
            p[(u32)j] = F32(0x7c8);
        } else {
            size = 8;
            ((u8 *)p)[0] = 0;
            ((u8 *)p)[1] = 0;
            ((u8 *)p)[2] = 0;
            ((u8 *)p)[3] = 0;
            p[1] = F32(0x7c8);
        }
        break;
    }
    DWCi_SendReliable(b, a, p, size);
    if (p != buf) {
        DWC_Free(4, p, 0);
    }
    t = OS_GetTick();
    *(u64 *)(DWCi_GetMatchCnt() + 0x658) = t;
}

#pragma thumb reset
