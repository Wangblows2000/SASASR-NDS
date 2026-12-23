// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    void (*f1c)(s32 code, s32 arg);
    u32 f20;
    u32 f24;
} UnkStruct_0211eca0;

typedef struct {
    s16 apiid;
    s16 err;
} UnkStruct_02078370;

extern UnkStruct_0211eca0 sAossWcm;

s32 WCM_SearchAsync(u32 a, u32 b, u32 c);
s32 WCM_ConnectAsync(u32 a, u32 b, u32 c);
s32 WCM_CleanupAsync(void);
void WCM_Finish(void);

void AOSS_WcmNotify(UnkStruct_02078370 *arg) {
    if (arg == NULL) {
        return;
    }
    switch (arg->apiid) {
    case 1:
        if (arg->err == 0) {
            if (sAossWcm.f18 == 4) {
                sAossWcm.f18 = 3;
                if (sAossWcm.f1c != NULL) {
                    sAossWcm.f1c(6, 0);
                }
            } else if (sAossWcm.f18 == 6) {
                if (WCM_SearchAsync(sAossWcm.f10, sAossWcm.f14, sAossWcm.f4) != 3) {
                    sAossWcm.f18 = 3;
                    if (sAossWcm.f1c != NULL) {
                        sAossWcm.f1c(2, 0);
                    }
                }
            } else if (sAossWcm.f18 == 8) {
                if (WCM_ConnectAsync(sAossWcm.f20, sAossWcm.f24, sAossWcm.fc) != 3) {
                    sAossWcm.f18 = 3;
                    if (sAossWcm.f1c != NULL) {
                        sAossWcm.f1c(2, 0);
                    }
                }
            }
        } else {
            sAossWcm.f18 = 1;
            if (sAossWcm.f1c != NULL) {
                sAossWcm.f1c(2, 0);
            }
        }
        break;
    case 3:
        if (arg->err == 0) {
            if (sAossWcm.f18 == 6) {
                sAossWcm.f18 = 5;
                if (sAossWcm.f1c != NULL) {
                    sAossWcm.f1c(8, 0);
                }
            }
        } else {
            sAossWcm.f18 = 3;
            if (sAossWcm.f1c != NULL) {
                sAossWcm.f1c(9, 0);
            }
        }
        break;
    case 5:
        if (arg->err == 0) {
            if (sAossWcm.f18 == 8) {
                sAossWcm.f18 = 7;
                if (sAossWcm.f1c != NULL) {
                    sAossWcm.f1c(0xc, 0);
                }
            }
        } else {
            sAossWcm.f18 = 3;
            if (sAossWcm.f1c != NULL) {
                sAossWcm.f1c(0xd, 0);
            }
        }
        break;
    case 4:
        if (arg->err == 0) {
            if (sAossWcm.f18 == 4) {
                sAossWcm.f18 = 3;
                if (sAossWcm.f1c != NULL) {
                    sAossWcm.f1c(0xa, 0);
                }
            } else if (sAossWcm.f18 == 6) {
                if (WCM_SearchAsync(sAossWcm.f10, sAossWcm.f14, sAossWcm.f4) != 3) {
                    sAossWcm.f18 = 3;
                    if (sAossWcm.f1c != NULL) {
                        sAossWcm.f1c(2, 0);
                    }
                }
            } else if (sAossWcm.f18 == 2) {
                if (WCM_CleanupAsync() != 3) {
                    sAossWcm.f18 = 3;
                    if (sAossWcm.f1c != NULL) {
                        sAossWcm.f1c(2, 0);
                    }
                }
            } else if (sAossWcm.f18 == 8) {
                if (WCM_ConnectAsync(sAossWcm.f20, sAossWcm.f24, sAossWcm.fc) != 3) {
                    sAossWcm.f18 = 3;
                    if (sAossWcm.f1c != NULL) {
                        sAossWcm.f1c(2, 0);
                    }
                }
            }
        } else {
            sAossWcm.f18 = 3;
            if (sAossWcm.f1c != NULL) {
                sAossWcm.f1c(0xb, 0);
            }
        }
        break;
    case 6:
        if (arg->err == 0) {
            if (sAossWcm.f18 == 4) {
                sAossWcm.f18 = 3;
                if (sAossWcm.f1c != NULL) {
                    sAossWcm.f1c(0xe, 0);
                }
            } else if (sAossWcm.f18 == 6) {
                if (WCM_SearchAsync(sAossWcm.f10, sAossWcm.f14, sAossWcm.f4) != 3) {
                    sAossWcm.f18 = 3;
                    if (sAossWcm.f1c != NULL) {
                        sAossWcm.f1c(2, 0);
                    }
                }
            } else if (sAossWcm.f18 == 2) {
                if (WCM_CleanupAsync() != 3) {
                    sAossWcm.f18 = 3;
                    if (sAossWcm.f1c != NULL) {
                        sAossWcm.f1c(2, 0);
                    }
                }
            } else if (sAossWcm.f18 == 8) {
                if (WCM_ConnectAsync(sAossWcm.f20, sAossWcm.f24, sAossWcm.fc) != 3) {
                    sAossWcm.f18 = 3;
                    if (sAossWcm.f1c != NULL) {
                        sAossWcm.f1c(2, 0);
                    }
                }
            } else {
                sAossWcm.f18 = 3;
            }
        } else {
            sAossWcm.f18 = 3;
            if (sAossWcm.f1c != NULL) {
                sAossWcm.f1c(0xf, 0);
            }
        }
        break;
    case 2:
        if (arg->err == 0) {
            if (sAossWcm.f18 == 2) {
                WCM_Finish();
                sAossWcm.f18 = 0;
                if (sAossWcm.f1c != NULL) {
                    sAossWcm.f1c(0x14, 0);
                }
            }
        } else {
            sAossWcm.f18 = 3;
            if (sAossWcm.f1c != NULL) {
                sAossWcm.f1c(2, 0);
            }
        }
        break;
    case 7:
        if (sAossWcm.f18 == 5) {
            if (sAossWcm.f1c != NULL) {
                sAossWcm.f1c(5, 0);
            }
        }
        break;
    case 0:
    default:
        if (sAossWcm.f1c != NULL) {
            sAossWcm.f1c(1, 0);
        }
        break;
    }
}

#pragma thumb reset
