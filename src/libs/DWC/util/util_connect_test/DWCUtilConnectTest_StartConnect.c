#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0xf4];
    u8 ff4;
} UnkStruct_0208897c;

typedef struct {
    u8 pad0[0xa];
    u8 fa;
    u8 padb[0x14 - 0xb];
} UnkParam_020fdd04;

extern UnkParam_020fdd04 kAcConfig_util_connect_test;
UnkStruct_0208897c *DWCUtilConfig_GetEdited(void);
void MIi_CpuCopy32(const void *src, void *dst, u32 n);
void DWCUtil_GetSceneArgs(s32 *a, s32 *b);
BOOL DWC_AC_Create(UnkParam_020fdd04 *p);
void OS_Terminate(void);
void DWCi_AC_InsertApInfo(u8 a, UnkStruct_0208897c *s);
void DWCUtilTask_Add(s32 a, void (*cb)(void), s32 b, s32 c);
void DWCUtilConnectTest_ProcessConnect(void);

void DWCUtilConnectTest_StartConnect(void) {
    UnkParam_020fdd04 prm;
    s32 v;
    UnkStruct_0208897c *s = DWCUtilConfig_GetEdited();
    MIi_CpuCopy32(&kAcConfig_util_connect_test, &prm, sizeof(prm));
    DWCUtil_GetSceneArgs(NULL, &v);
    if (v == 2) {
        prm.fa = 4;
    } else {
        prm.fa = s->ff4 + 1;
    }
    if (!DWC_AC_Create(&prm)) {
        OS_Terminate();
    }
    if (v == 0) {
        DWCi_AC_InsertApInfo(s->ff4, s);
    }
    DWCUtilTask_Add(0, DWCUtilConnectTest_ProcessConnect, 0, 0x78);
}

#pragma thumb reset
