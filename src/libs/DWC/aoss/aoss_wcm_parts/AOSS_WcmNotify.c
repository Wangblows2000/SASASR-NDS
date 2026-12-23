// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

#pragma thumb on

void AOSS_WcmNotify(UnkStruct_02078370 *arg) {
    if (arg == NULL) {
        return;
    }
    switch (arg->apiid) {
    case 1:
        if (arg->err == 0) {
            if (sAossWcm.state == 4) {
                sAossWcm.state = 3;
                if (sAossWcm.callback != NULL) {
                    sAossWcm.callback(6, 0);
                }
            } else if (sAossWcm.state == 6) {
                if (WCM_SearchAsync((u32)sAossWcm.bssid, (u32)sAossWcm.ssid, sAossWcm.searchOption) != 3) {
                    sAossWcm.state = 3;
                    if (sAossWcm.callback != NULL) {
                        sAossWcm.callback(2, 0);
                    }
                }
            } else if (sAossWcm.state == 8) {
                if (WCM_ConnectAsync((u16 *)(u32)sAossWcm.bssDesc, (WCMWepDesc *)(u32)sAossWcm.wepDesc, (void *)sAossWcm.connectOption) != 3) {
                    sAossWcm.state = 3;
                    if (sAossWcm.callback != NULL) {
                        sAossWcm.callback(2, 0);
                    }
                }
            }
        } else {
            sAossWcm.state = 1;
            if (sAossWcm.callback != NULL) {
                sAossWcm.callback(2, 0);
            }
        }
        break;
    case 3:
        if (arg->err == 0) {
            if (sAossWcm.state == 6) {
                sAossWcm.state = 5;
                if (sAossWcm.callback != NULL) {
                    sAossWcm.callback(8, 0);
                }
            }
        } else {
            sAossWcm.state = 3;
            if (sAossWcm.callback != NULL) {
                sAossWcm.callback(9, 0);
            }
        }
        break;
    case 5:
        if (arg->err == 0) {
            if (sAossWcm.state == 8) {
                sAossWcm.state = 7;
                if (sAossWcm.callback != NULL) {
                    sAossWcm.callback(0xc, 0);
                }
            }
        } else {
            sAossWcm.state = 3;
            if (sAossWcm.callback != NULL) {
                sAossWcm.callback(0xd, 0);
            }
        }
        break;
    case 4:
        if (arg->err == 0) {
            if (sAossWcm.state == 4) {
                sAossWcm.state = 3;
                if (sAossWcm.callback != NULL) {
                    sAossWcm.callback(0xa, 0);
                }
            } else if (sAossWcm.state == 6) {
                if (WCM_SearchAsync((u32)sAossWcm.bssid, (u32)sAossWcm.ssid, sAossWcm.searchOption) != 3) {
                    sAossWcm.state = 3;
                    if (sAossWcm.callback != NULL) {
                        sAossWcm.callback(2, 0);
                    }
                }
            } else if (sAossWcm.state == 2) {
                if (WCM_CleanupAsync() != 3) {
                    sAossWcm.state = 3;
                    if (sAossWcm.callback != NULL) {
                        sAossWcm.callback(2, 0);
                    }
                }
            } else if (sAossWcm.state == 8) {
                if (WCM_ConnectAsync((u16 *)(u32)sAossWcm.bssDesc, (WCMWepDesc *)(u32)sAossWcm.wepDesc, (void *)sAossWcm.connectOption) != 3) {
                    sAossWcm.state = 3;
                    if (sAossWcm.callback != NULL) {
                        sAossWcm.callback(2, 0);
                    }
                }
            }
        } else {
            sAossWcm.state = 3;
            if (sAossWcm.callback != NULL) {
                sAossWcm.callback(0xb, 0);
            }
        }
        break;
    case 6:
        if (arg->err == 0) {
            if (sAossWcm.state == 4) {
                sAossWcm.state = 3;
                if (sAossWcm.callback != NULL) {
                    sAossWcm.callback(0xe, 0);
                }
            } else if (sAossWcm.state == 6) {
                if (WCM_SearchAsync((u32)sAossWcm.bssid, (u32)sAossWcm.ssid, sAossWcm.searchOption) != 3) {
                    sAossWcm.state = 3;
                    if (sAossWcm.callback != NULL) {
                        sAossWcm.callback(2, 0);
                    }
                }
            } else if (sAossWcm.state == 2) {
                if (WCM_CleanupAsync() != 3) {
                    sAossWcm.state = 3;
                    if (sAossWcm.callback != NULL) {
                        sAossWcm.callback(2, 0);
                    }
                }
            } else if (sAossWcm.state == 8) {
                if (WCM_ConnectAsync((u16 *)(u32)sAossWcm.bssDesc, (WCMWepDesc *)(u32)sAossWcm.wepDesc, (void *)sAossWcm.connectOption) != 3) {
                    sAossWcm.state = 3;
                    if (sAossWcm.callback != NULL) {
                        sAossWcm.callback(2, 0);
                    }
                }
            } else {
                sAossWcm.state = 3;
            }
        } else {
            sAossWcm.state = 3;
            if (sAossWcm.callback != NULL) {
                sAossWcm.callback(0xf, 0);
            }
        }
        break;
    case 2:
        if (arg->err == 0) {
            if (sAossWcm.state == 2) {
                WCM_Finish();
                sAossWcm.state = 0;
                if (sAossWcm.callback != NULL) {
                    sAossWcm.callback(0x14, 0);
                }
            }
        } else {
            sAossWcm.state = 3;
            if (sAossWcm.callback != NULL) {
                sAossWcm.callback(2, 0);
            }
        }
        break;
    case 7:
        if (sAossWcm.state == 5) {
            if (sAossWcm.callback != NULL) {
                sAossWcm.callback(5, 0);
            }
        }
        break;
    case 0:
    default:
        if (sAossWcm.callback != NULL) {
            sAossWcm.callback(1, 0);
        }
        break;
    }
}

#pragma thumb reset
