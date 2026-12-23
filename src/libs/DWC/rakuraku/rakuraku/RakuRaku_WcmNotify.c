// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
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
} UnkStruct_0211ecf0;

typedef struct {
    s16 apiid;
    s16 err;
} UnkStruct_02078370;

extern UnkStruct_0211ecf0 sRakuRaku;
extern void (*sRakuRakuWcmCallback)(s32 code, s32 arg);

s32 WCM_SearchAsync(u32 a, u32 b, u32 c);
s32 WCM_ConnectAsync(u32 a, u32 b, u32 c);
s32 WCM_CleanupAsync(void);
void WCM_Finish(void);

void RakuRaku_WcmNotify(UnkStruct_02078370 *arg) {
    if (arg == NULL) {
        return;
    }
    switch (arg->apiid) {
    case 1:
        if (arg->err == 0) {
            if (sRakuRaku.f2c == 4) {
                sRakuRaku.f2c = 3;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(6, 0);
                }
            } else if (sRakuRaku.f2c == 6) {
                if (WCM_SearchAsync(sRakuRaku.f44, sRakuRaku.f48, sRakuRaku.f60) != 3) {
                    sRakuRaku.f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if (sRakuRaku.f2c == 8) {
                if (WCM_ConnectAsync(sRakuRaku.f4c, sRakuRaku.f28, sRakuRaku.f58) != 3) {
                    sRakuRaku.f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            }
        } else {
            sRakuRaku.f2c = 1;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(2, 0);
            }
        }
        break;
    case 3:
        if (arg->err == 0) {
            if (sRakuRaku.f2c == 6) {
                sRakuRaku.f2c = 5;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(8, 0);
                }
            }
        } else {
            sRakuRaku.f2c = 3;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(9, 0);
            }
        }
        break;
    case 5:
        if (arg->err == 0) {
            if (sRakuRaku.f2c == 8) {
                sRakuRaku.f2c = 7;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(0xc, 0);
                }
            }
        } else {
            sRakuRaku.f2c = 3;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(0xd, 0);
            }
        }
        break;
    case 4:
        if (arg->err == 0) {
            if (sRakuRaku.f2c == 4) {
                sRakuRaku.f2c = 3;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(0xa, 0);
                }
            } else if (sRakuRaku.f2c == 6) {
                if (WCM_SearchAsync(sRakuRaku.f44, sRakuRaku.f48, sRakuRaku.f60) != 3) {
                    sRakuRaku.f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if (sRakuRaku.f2c == 2) {
                if (WCM_CleanupAsync() != 3) {
                    sRakuRaku.f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if (sRakuRaku.f2c == 8) {
                if (WCM_ConnectAsync(sRakuRaku.f4c, sRakuRaku.f28, sRakuRaku.f58) != 3) {
                    sRakuRaku.f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            }
        } else {
            sRakuRaku.f2c = 3;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(0xb, 0);
            }
        }
        break;
    case 6:
        if (arg->err == 0) {
            if (sRakuRaku.f2c == 4) {
                sRakuRaku.f2c = 3;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(0xe, 0);
                }
            } else if (sRakuRaku.f2c == 6) {
                if (WCM_SearchAsync(sRakuRaku.f44, sRakuRaku.f48, sRakuRaku.f60) != 3) {
                    sRakuRaku.f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if (sRakuRaku.f2c == 2) {
                if (WCM_CleanupAsync() != 3) {
                    sRakuRaku.f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if (sRakuRaku.f2c == 8) {
                if (WCM_ConnectAsync(sRakuRaku.f4c, sRakuRaku.f28, sRakuRaku.f58) != 3) {
                    sRakuRaku.f2c = 3;
                    if (sRakuRakuWcmCallback != NULL) {
                        sRakuRakuWcmCallback(2, 0);
                    }
                }
            } else if (sRakuRaku.f2c == 7) {
                sRakuRaku.f2c = 3;
            }
        } else {
            sRakuRaku.f2c = 3;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(0xf, 0);
            }
        }
        break;
    case 2:
        if (arg->err == 0) {
            if (sRakuRaku.f2c == 2) {
                WCM_Finish();
                sRakuRaku.f2c = 0;
                if (sRakuRakuWcmCallback != NULL) {
                    sRakuRakuWcmCallback(0x14, 0);
                }
            }
        } else {
            sRakuRaku.f2c = 3;
            if (sRakuRakuWcmCallback != NULL) {
                sRakuRakuWcmCallback(2, 0);
            }
        }
        break;
    case 7:
        if (sRakuRaku.f2c == 5) {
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
        sRakuRaku.f2c = 0;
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
