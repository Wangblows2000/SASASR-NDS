#include <nitro/types.h>
#include <w47/wmwork.h>

#pragma thumb on

void MBi_MakeParentSendBuffer(u8 *p, u8 *work);
void MBi_FlushAndSendMP(u32 cmd, u32 arg, u8 *work);

void MBi_CommParentSendMsg(u8 v, u32 arg) {
    u8 tmp[5];
    tmp[0] = v;
    MBi_MakeParentSendBuffer(tmp, gMBParentWork);
    MBi_FlushAndSendMP(6, arg, gMBParentWork);
}

#pragma thumb reset
