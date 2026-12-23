#include <nitro/types.h>

#pragma thumb on

typedef struct { u8 b[0xe8]; } UnkStruct_0207f610;
s32 RakuRaku_GetSettings(UnkStruct_0207f610 *p);
void OS_Terminate(void);
void DWCUtilConfig_ImportRakuRaku(UnkStruct_0207f610 *p);

void DWCUtilRakuRakuClient_SaveSettings(void) {
    UnkStruct_0207f610 buf;
    if (RakuRaku_GetSettings(&buf) != 1) {
        OS_Terminate();
    }
    DWCUtilConfig_ImportRakuRaku(&buf);
}

#pragma thumb reset
