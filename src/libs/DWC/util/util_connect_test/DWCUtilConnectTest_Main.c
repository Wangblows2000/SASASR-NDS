/* templates.py: lifted from the ROM instruction stream, verified by match.py. */
#include <nitro/types.h>

#pragma thumb on

s32 DWCUtilConnectTest_unk_02087424();
s32 DWCUtilConnectTest_unk_02087428();
s32 DWCUtilConnectTest_unk_0208742c();

void DWCUtilConnectTest_Main(void) {
    DWCUtilConnectTest_unk_02087424();
    DWCUtilConnectTest_unk_02087428();
    DWCUtilConnectTest_unk_0208742c();
}

#pragma thumb reset
