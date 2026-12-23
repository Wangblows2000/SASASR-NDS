#include <nitro/types.h>

#pragma thumb on

typedef struct UnkWm_020d1e10 {
    u8 pad0[0x14e4];
    u32 state[16];  /* 0x14e4 */
} UnkWm_020d1e10;

extern UnkWm_020d1e10 *gMBParentWork;

void MIi_CpuClear16(u32 val, void *dst, u32 len);
int MBi_CommParentSendMsg(u32 type, u32 mask);
int MBi_CommParentSendDLFileInfo(void);
int MBi_CommParentSendBlock(void);

void MBi_CommParentSendData(void) {
    u16 m[5];
    u16 i;
    int r;

    MIi_CpuClear16(0, m, sizeof(m));
    for (i = 1; i <= 15; i++) {
        switch (gMBParentWork->state[i]) {
        case 2:
            m[0] |= (u16)(1 << i);
            break;
        case 5:
            m[1] |= (u16)(1 << i);
            break;
        case 4:
            m[2] |= (u16)(1 << i);
            break;
        case 8:
            m[3] |= (u16)(1 << i);
            break;
        case 11:
            m[4] |= (u16)(1 << i);
            break;
        }
    }
    if (m[3]) {
        r = MBi_CommParentSendMsg(5, m[3]);
    } else if (m[0]) {
        r = MBi_CommParentSendMsg(1, m[0]);
    } else if (m[4]) {
        r = MBi_CommParentSendMsg(6, m[4]);
    } else if (m[2]) {
        r = MBi_CommParentSendMsg(2, m[2]);
    } else if (m[1]) {
        r = MBi_CommParentSendDLFileInfo();
    } else {
        r = MBi_CommParentSendBlock();
    }
    if (r == 0x15) {
        MBi_CommParentSendMsg(0, 0xffff);
    }
}

#pragma thumb reset
