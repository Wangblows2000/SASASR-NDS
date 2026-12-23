#include <nitro/types.h>
#include <w24/mod2.h>

#pragma thumb on

void DWC_Http_Destroy(u8 *o);
void DWC_Auth_Destroy(void);

void DWC_Netcheck_Destroy(void) {
    W24FreeFn fr = ((W24Cfg *)(sNetcheck_dwc_netcheck.ctx + 0x1108))->free;
    if (sNetcheck_dwc_netcheck.obj != NULL) {
        DWC_Http_Destroy(sNetcheck_dwc_netcheck.obj);
        fr(0, sNetcheck_dwc_netcheck.obj, 0);
        sNetcheck_dwc_netcheck.obj = NULL;
    }
    DWC_Auth_Destroy();
    if (sNetcheck_dwc_netcheck.ctx != NULL) {
        if (*(void **)(sNetcheck_dwc_netcheck.ctx + 0x1114) != NULL) {
            fr(0, *(void **)(sNetcheck_dwc_netcheck.ctx + 0x1114), 0);
            *(void **)(sNetcheck_dwc_netcheck.ctx + 0x1114) = NULL;
        }
        if (*(void **)(sNetcheck_dwc_netcheck.ctx + 0x1118) != NULL) {
            fr(0, *(void **)(sNetcheck_dwc_netcheck.ctx + 0x1118), 0);
            *(void **)(sNetcheck_dwc_netcheck.ctx + 0x1118) = NULL;
        }
        fr(0, sNetcheck_dwc_netcheck.ctx, 0);
        sNetcheck_dwc_netcheck.ctx = NULL;
    }
}

#pragma thumb reset
