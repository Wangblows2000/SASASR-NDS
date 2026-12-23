#include <nitro/types.h>

#pragma thumb on

extern void *SOCLiConfigPtr;

void OSi_ReferSymbol(void *p);
void SOCLi_InitSocketCount(void);
void SOCLi_StartupCPS(void);
int SOCLi_StartupSOCL(void);
void SOCLi_CleanupCPS(void);

int SOCL_Startup(void *x) {
    int r;
    OSi_ReferSymbol((void *)0x02000c10);
    if (SOCLiConfigPtr != 0) {
        return 0;
    }
    SOCLi_InitSocketCount();
    SOCLiConfigPtr = x;
    SOCLi_StartupCPS();
    r = SOCLi_StartupSOCL();
    if (r < 0) {
        SOCLi_CleanupCPS();
        SOCLiConfigPtr = 0;
    }
    return r;
}

#pragma thumb reset
