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
} UnkEnt_020975d8;

u8 *DWCi_GetMatchCnt(void);
s32 DWCi_NodeInfoList_GetCount(void);
UnkEnt_020975d8 *DWCi_NodeInfoList_GetByIndex(s32);
u32 *DWCi_NodeInfoList_GetHost(void);
BOOL DWCi_CancelPreConnectedClientProcess(u32);
void DWCi_DropUnsyncedClients(void);
void DWCi_SendMatchSynPacket(s32, u8);
void DWCi_SendMatchSynAckToAll(void);
void DWCi_PostProcessConnection(s32);
u64 OS_GetTick(void);

#define F32(o) (*(u32 *)(DWCi_GetMatchCnt() + (o)))
#define F16(o) (*(u16 *)(DWCi_GetMatchCnt() + (o)))
#define F8(o) (*(u8 *)(DWCi_GetMatchCnt() + (o)))
#define F64(o) (*(u64 *)(DWCi_GetMatchCnt() + (o)))

static inline UnkEnt_020975d8 *Self(void) {
    return (UnkEnt_020975d8 *)(DWCi_GetMatchCnt() + 0x554);
}

BOOL DWCi_ProcessMatchSynTimeout(void) {
    u64 elapsed;
    u64 now;
    s32 i;
    u8 id;

    if (F32(0x61c) == 8 || F32(0x61c) == 0x13 || F32(0x61c) == 0x17 || F32(0x61c) == 0x14) {
        now = OS_GetTick();
        elapsed = ((now - F64(0x658)) * 64) / 0x82ea;
    } else {
        return TRUE;
    }
    switch ((s32)F32(0x61c)) {
    case 8:
        if (F64(0x670) < elapsed) {
            DWCi_NodeInfoList_GetCount();
            F32(0x57c) = 0;
            if (DWCi_CancelPreConnectedClientProcess(*DWCi_NodeInfoList_GetHost()) == 0) {
                return FALSE;
            }
        }
        break;
    case 0x13:
        if (6000 < elapsed) {
            F8(0x62c)++;
            if (F8(0x62c) > 5) {
                F8(0x62c) = 0;
                now = OS_GetTick();
                F64(0x658) = now;
                DWCi_DropUnsyncedClients();
            } else {
                for (i = 1; i < DWCi_NodeInfoList_GetCount(); i++) {
                    id = DWCi_NodeInfoList_GetByIndex(i)->unk16;
                    if (!(F32(0x650) & (1 << id))) {
                        DWCi_SendMatchSynPacket(id, 2);
                    }
                }
                id = Self()->unk16;
                if (!(F32(0x650) & (1 << id))) {
                    DWCi_SendMatchSynPacket(id, 2);
                }
            }
        }
        break;
    case 0x17:
        if (3000 < elapsed) {
            DWCi_SendMatchSynAckToAll();
        }
        break;
    case 0x14:
        if (F16(0x630) < elapsed) {
            DWCi_PostProcessConnection(3);
        }
        break;
    }
    return TRUE;
}

#pragma thumb reset
