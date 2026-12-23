#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} UnkStruct_0208ac04;

extern UnkStruct_0208ac04 *sWork_mov_mbp;
extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int e);
extern void MI_CpuCopy8(const void *src, void *dst, u32 size);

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

#pragma thumb reset
