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

extern UnkStruct_0211eca0 data_0211eca0;

s32 func_020b50a8(u32 a, u32 b, u32 c);
s32 func_020b516c(u32 a, u32 b, u32 c);
s32 func_020b5044(void);
void func_020b4f60(void);

void func_02078370(UnkStruct_02078370 *arg) {
    if (arg == NULL) {
        return;
    }
    switch (arg->apiid) {
    case 1:
        if (arg->err == 0) {
            if (data_0211eca0.f18 == 4) {
                data_0211eca0.f18 = 3;
                if (data_0211eca0.f1c != NULL) {
                    data_0211eca0.f1c(6, 0);
                }
            } else if (data_0211eca0.f18 == 6) {
                if (func_020b50a8(data_0211eca0.f10, data_0211eca0.f14, data_0211eca0.f4) != 3) {
                    data_0211eca0.f18 = 3;
                    if (data_0211eca0.f1c != NULL) {
                        data_0211eca0.f1c(2, 0);
                    }
                }
            } else if (data_0211eca0.f18 == 8) {
                if (func_020b516c(data_0211eca0.f20, data_0211eca0.f24, data_0211eca0.fc) != 3) {
                    data_0211eca0.f18 = 3;
                    if (data_0211eca0.f1c != NULL) {
                        data_0211eca0.f1c(2, 0);
                    }
                }
            }
        } else {
            data_0211eca0.f18 = 1;
            if (data_0211eca0.f1c != NULL) {
                data_0211eca0.f1c(2, 0);
            }
        }
        break;
    case 3:
        if (arg->err == 0) {
            if (data_0211eca0.f18 == 6) {
                data_0211eca0.f18 = 5;
                if (data_0211eca0.f1c != NULL) {
                    data_0211eca0.f1c(8, 0);
                }
            }
        } else {
            data_0211eca0.f18 = 3;
            if (data_0211eca0.f1c != NULL) {
                data_0211eca0.f1c(9, 0);
            }
        }
        break;
    case 5:
        if (arg->err == 0) {
            if (data_0211eca0.f18 == 8) {
                data_0211eca0.f18 = 7;
                if (data_0211eca0.f1c != NULL) {
                    data_0211eca0.f1c(0xc, 0);
                }
            }
        } else {
            data_0211eca0.f18 = 3;
            if (data_0211eca0.f1c != NULL) {
                data_0211eca0.f1c(0xd, 0);
            }
        }
        break;
    case 4:
        if (arg->err == 0) {
            if (data_0211eca0.f18 == 4) {
                data_0211eca0.f18 = 3;
                if (data_0211eca0.f1c != NULL) {
                    data_0211eca0.f1c(0xa, 0);
                }
            } else if (data_0211eca0.f18 == 6) {
                if (func_020b50a8(data_0211eca0.f10, data_0211eca0.f14, data_0211eca0.f4) != 3) {
                    data_0211eca0.f18 = 3;
                    if (data_0211eca0.f1c != NULL) {
                        data_0211eca0.f1c(2, 0);
                    }
                }
            } else if (data_0211eca0.f18 == 2) {
                if (func_020b5044() != 3) {
                    data_0211eca0.f18 = 3;
                    if (data_0211eca0.f1c != NULL) {
                        data_0211eca0.f1c(2, 0);
                    }
                }
            } else if (data_0211eca0.f18 == 8) {
                if (func_020b516c(data_0211eca0.f20, data_0211eca0.f24, data_0211eca0.fc) != 3) {
                    data_0211eca0.f18 = 3;
                    if (data_0211eca0.f1c != NULL) {
                        data_0211eca0.f1c(2, 0);
                    }
                }
            }
        } else {
            data_0211eca0.f18 = 3;
            if (data_0211eca0.f1c != NULL) {
                data_0211eca0.f1c(0xb, 0);
            }
        }
        break;
    case 6:
        if (arg->err == 0) {
            if (data_0211eca0.f18 == 4) {
                data_0211eca0.f18 = 3;
                if (data_0211eca0.f1c != NULL) {
                    data_0211eca0.f1c(0xe, 0);
                }
            } else if (data_0211eca0.f18 == 6) {
                if (func_020b50a8(data_0211eca0.f10, data_0211eca0.f14, data_0211eca0.f4) != 3) {
                    data_0211eca0.f18 = 3;
                    if (data_0211eca0.f1c != NULL) {
                        data_0211eca0.f1c(2, 0);
                    }
                }
            } else if (data_0211eca0.f18 == 2) {
                if (func_020b5044() != 3) {
                    data_0211eca0.f18 = 3;
                    if (data_0211eca0.f1c != NULL) {
                        data_0211eca0.f1c(2, 0);
                    }
                }
            } else if (data_0211eca0.f18 == 8) {
                if (func_020b516c(data_0211eca0.f20, data_0211eca0.f24, data_0211eca0.fc) != 3) {
                    data_0211eca0.f18 = 3;
                    if (data_0211eca0.f1c != NULL) {
                        data_0211eca0.f1c(2, 0);
                    }
                }
            } else {
                data_0211eca0.f18 = 3;
            }
        } else {
            data_0211eca0.f18 = 3;
            if (data_0211eca0.f1c != NULL) {
                data_0211eca0.f1c(0xf, 0);
            }
        }
        break;
    case 2:
        if (arg->err == 0) {
            if (data_0211eca0.f18 == 2) {
                func_020b4f60();
                data_0211eca0.f18 = 0;
                if (data_0211eca0.f1c != NULL) {
                    data_0211eca0.f1c(0x14, 0);
                }
            }
        } else {
            data_0211eca0.f18 = 3;
            if (data_0211eca0.f1c != NULL) {
                data_0211eca0.f1c(2, 0);
            }
        }
        break;
    case 7:
        if (data_0211eca0.f18 == 5) {
            if (data_0211eca0.f1c != NULL) {
                data_0211eca0.f1c(5, 0);
            }
        }
        break;
    case 0:
    default:
        if (data_0211eca0.f1c != NULL) {
            data_0211eca0.f1c(1, 0);
        }
        break;
    }
}

#pragma thumb reset
