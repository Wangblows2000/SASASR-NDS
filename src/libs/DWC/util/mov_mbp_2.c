#include <nitro/types.h>
#include "libs/DWC/util/mov_mbp.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_system.h"

typedef struct UnkStruct_0208ac04 UnkStruct_0208ac04;
typedef struct UnkStruct_0208ac84 UnkStruct_0208ac84;
typedef struct UnkStruct_0208aca8 UnkStruct_0208aca8;

struct UnkStruct_0208ac84 {
    u16 f0;
    u16 f2;
    u8 pad4[0xa];
    u8 tab[1][0x1e];
};

struct UnkStruct_0208ac04 {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
};

struct UnkStruct_0208aca8 {
    u16 f0;
    u16 f2;
    u8 pad4[0xa];
    MBPChildInfo tab[1];
};

#pragma thumb on

int DWCi_MOV_MBP_GetChildState(int aid) {
    UnkStruct_0208ac04 st;
    int e;
    u16 bit;
    e = OS_DisableInterrupts();
    bit = 1 << aid;
    if (!(sWork_mov_mbp->f2 & bit)) {
        OS_RestoreInterrupts(e);
        return 0;
    }
    MI_CpuCopy8(sWork_mov_mbp, &st, 0xe);
    OS_RestoreInterrupts(e);
    if (st.f4 & bit) return 2;
    if (st.f6 & bit) return 3;
    if (st.f8 & bit) return 4;
    if (st.fa & bit) return 5;
    if (st.fc & bit) return 6;
    return 1;
}

void *DWCi_MOV_MBP_GetChildInfo(int aid) {
    UnkStruct_0208ac84 *p = (UnkStruct_0208ac84 *)sWork_mov_mbp;
    if (p->f2 & (1 << aid)) {
        return p->tab[aid - 1];
    }
    return 0;
}

u16 DWCi_MOV_MBP_GetPlayerNo(const u8 *mac) {
    UnkStruct_0208aca8 *p = (UnkStruct_0208aca8 *)sWork_mov_mbp;
    u16 bitmap = p->f2;
    u16 i;
    for (i = 1; i < 2; i++) {
        if ((1 << i) & bitmap) {
            int n = i - 1;
            const u8 *m = p->tab[n].macAddress;
            if (mac[0] == m[0] && mac[1] == m[1] &&
                mac[2] == m[2] && mac[3] == m[3] &&
                mac[4] == m[4] && mac[5] == m[5]) {
                return p->tab[n].playerNo;
            }
        }
    }
    return 0;
}

#pragma thumb reset

