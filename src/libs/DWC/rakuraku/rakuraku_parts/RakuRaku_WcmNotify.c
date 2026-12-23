// cc: 2.0/sp2p3
#include <nitro/types.h>
#include "libs/DWC/rakuraku/rakuraku.h"
#include "libs/DWC/aoss/aoss_wcm.h"
#include "libs/NitroWiFi/WCM/wcm_system.h"

typedef struct UnkStruct_0211ecf0_RakuRaku_WcmNotify UnkStruct_0211ecf0_RakuRaku_WcmNotify;

struct UnkStruct_0211ecf0_RakuRaku_WcmNotify {
    u8 pad0[0x28];
    u32 f28;
    u32 f2c;
    u8 pad30[0x14];
    u32 f44;
    u32 f48;
    u32 f4c;
    u8 pad50[8];
    u32 f58;
    u8 pad5c[4];
    u32 f60;
};

#pragma thumb on

void RakuRaku_WcmNotify(UnkStruct_02078370 *arg) {
    if (arg == NULL) {
        return;
    }
    switch (arg->apiid) {
    case 1:
        if (arg->err == 0) {
            if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 4) {
                (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(6, 0);
                }
            } else if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 6) {
                if (WCM_SearchAsync((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f44, (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f48, (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f60) != 3) {
                    (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 8) {
                if (WCM_ConnectAsync((u16 *)(*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f4c, (WCMWepDesc *)(*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f28, (void *)(*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f58) != 3) {
                    (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            }
        } else {
            (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 1;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(2, 0);
            }
        }
        break;
    case 3:
        if (arg->err == 0) {
            if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 6) {
                (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 5;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(8, 0);
                }
            }
        } else {
            (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(9, 0);
            }
        }
        break;
    case 5:
        if (arg->err == 0) {
            if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 8) {
                (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 7;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(0xc, 0);
                }
            }
        } else {
            (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(0xd, 0);
            }
        }
        break;
    case 4:
        if (arg->err == 0) {
            if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 4) {
                (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(0xa, 0);
                }
            } else if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 6) {
                if (WCM_SearchAsync((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f44, (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f48, (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f60) != 3) {
                    (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 2) {
                if (WCM_CleanupAsync() != 3) {
                    (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 8) {
                if (WCM_ConnectAsync((u16 *)(*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f4c, (WCMWepDesc *)(*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f28, (void *)(*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f58) != 3) {
                    (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            }
        } else {
            (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(0xb, 0);
            }
        }
        break;
    case 6:
        if (arg->err == 0) {
            if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 4) {
                (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(0xe, 0);
                }
            } else if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 6) {
                if (WCM_SearchAsync((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f44, (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f48, (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f60) != 3) {
                    (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 2) {
                if (WCM_CleanupAsync() != 3) {
                    (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 8) {
                if (WCM_ConnectAsync((u16 *)(*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f4c, (WCMWepDesc *)(*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f28, (void *)(*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f58) != 3) {
                    (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 7) {
                (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
            }
        } else {
            (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(0xf, 0);
            }
        }
        break;
    case 2:
        if (arg->err == 0) {
            if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 2) {
                WCM_Finish();
                (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 0;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(0x14, 0);
                }
            }
        } else {
            (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 3;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(2, 0);
            }
        }
        break;
    case 7:
        if ((*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c == 5) {
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(5, 0);
            }
        }
        break;
    case 8:
        if (sRakuRakuWcmCallback != NULL) {
            sRakuRakuWcmCallback(4, 0);
        }
        break;
    case 9:
        (*(UnkStruct_0211ecf0_RakuRaku_WcmNotify *)&sRakuRaku).f2c = 0;
        if (sRakuRakuWcmCallback != NULL) {
            sRakuRakuWcmCallback(3, 0);
        }
        break;
    case 0:
    default:
        if (sRakuRakuWcmCallback != NULL) {
            sRakuRakuWcmCallback(1, 0);
        }
        break;
    }
}

#pragma thumb reset
