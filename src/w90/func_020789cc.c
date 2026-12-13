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

extern UnkStruct_0211ecf0 data_0211ecf0;
extern void (*data_0211ed70)(s32 code, s32 arg);

s32 func_020b50a8(u32 a, u32 b, u32 c);
s32 func_020b516c(u32 a, u32 b, u32 c);
s32 func_020b5044(void);
void func_020b4f60(void);

void func_020789cc(UnkStruct_02078370 *arg) {
    if (arg == NULL) {
        return;
    }
    switch (arg->apiid) {
    case 1:
        if (arg->err == 0) {
            if (data_0211ecf0.f2c == 4) {
                data_0211ecf0.f2c = 3;
                if (data_0211ed70 != NULL) {
                    data_0211ed70(6, 0);
                }
            } else if (data_0211ecf0.f2c == 6) {
                if (func_020b50a8(data_0211ecf0.f44, data_0211ecf0.f48, data_0211ecf0.f60) != 3) {
                    data_0211ecf0.f2c = 3;
                    if (data_0211ed70 != NULL) {
                        data_0211ed70(2, 0);
                    }
                }
            } else if (data_0211ecf0.f2c == 8) {
                if (func_020b516c(data_0211ecf0.f4c, data_0211ecf0.f28, data_0211ecf0.f58) != 3) {
                    data_0211ecf0.f2c = 3;
                    if (data_0211ed70 != NULL) {
                        data_0211ed70(2, 0);
                    }
                }
            }
        } else {
            data_0211ecf0.f2c = 1;
            if (data_0211ed70 != NULL) {
                data_0211ed70(2, 0);
            }
        }
        break;
    case 3:
        if (arg->err == 0) {
            if (data_0211ecf0.f2c == 6) {
                data_0211ecf0.f2c = 5;
                if (data_0211ed70 != NULL) {
                    data_0211ed70(8, 0);
                }
            }
        } else {
            data_0211ecf0.f2c = 3;
            if (data_0211ed70 != NULL) {
                data_0211ed70(9, 0);
            }
        }
        break;
    case 5:
        if (arg->err == 0) {
            if (data_0211ecf0.f2c == 8) {
                data_0211ecf0.f2c = 7;
                if (data_0211ed70 != NULL) {
                    data_0211ed70(0xc, 0);
                }
            }
        } else {
            data_0211ecf0.f2c = 3;
            if (data_0211ed70 != NULL) {
                data_0211ed70(0xd, 0);
            }
        }
        break;
    case 4:
        if (arg->err == 0) {
            if (data_0211ecf0.f2c == 4) {
                data_0211ecf0.f2c = 3;
                if (data_0211ed70 != NULL) {
                    data_0211ed70(0xa, 0);
                }
            } else if (data_0211ecf0.f2c == 6) {
                if (func_020b50a8(data_0211ecf0.f44, data_0211ecf0.f48, data_0211ecf0.f60) != 3) {
                    data_0211ecf0.f2c = 3;
                    if (data_0211ed70 != NULL) {
                        data_0211ed70(2, 0);
                    }
                }
            } else if (data_0211ecf0.f2c == 2) {
                if (func_020b5044() != 3) {
                    data_0211ecf0.f2c = 3;
                    if (data_0211ed70 != NULL) {
                        data_0211ed70(2, 0);
                    }
                }
            } else if (data_0211ecf0.f2c == 8) {
                if (func_020b516c(data_0211ecf0.f4c, data_0211ecf0.f28, data_0211ecf0.f58) != 3) {
                    data_0211ecf0.f2c = 3;
                    if (data_0211ed70 != NULL) {
                        data_0211ed70(2, 0);
                    }
                }
            }
        } else {
            data_0211ecf0.f2c = 3;
            if (data_0211ed70 != NULL) {
                data_0211ed70(0xb, 0);
            }
        }
        break;
    case 6:
        if (arg->err == 0) {
            if (data_0211ecf0.f2c == 4) {
                data_0211ecf0.f2c = 3;
                if (data_0211ed70 != NULL) {
                    data_0211ed70(0xe, 0);
                }
            } else if (data_0211ecf0.f2c == 6) {
                if (func_020b50a8(data_0211ecf0.f44, data_0211ecf0.f48, data_0211ecf0.f60) != 3) {
                    data_0211ecf0.f2c = 3;
                    if (data_0211ed70 != NULL) {
                        data_0211ed70(2, 0);
                    }
                }
            } else if (data_0211ecf0.f2c == 2) {
                if (func_020b5044() != 3) {
                    data_0211ecf0.f2c = 3;
                    if (data_0211ed70 != NULL) {
                        data_0211ed70(2, 0);
                    }
                }
            } else if (data_0211ecf0.f2c == 8) {
                if (func_020b516c(data_0211ecf0.f4c, data_0211ecf0.f28, data_0211ecf0.f58) != 3) {
                    data_0211ecf0.f2c = 3;
                    if (data_0211ed70 != NULL) {
                        data_0211ed70(2, 0);
                    }
                }
            } else if (data_0211ecf0.f2c == 7) {
                data_0211ecf0.f2c = 3;
            }
        } else {
            data_0211ecf0.f2c = 3;
            if (data_0211ed70 != NULL) {
                data_0211ed70(0xf, 0);
            }
        }
        break;
    case 2:
        if (arg->err == 0) {
            if (data_0211ecf0.f2c == 2) {
                func_020b4f60();
                data_0211ecf0.f2c = 0;
                if (data_0211ed70 != NULL) {
                    data_0211ed70(0x14, 0);
                }
            }
        } else {
            data_0211ecf0.f2c = 3;
            if (data_0211ed70 != NULL) {
                data_0211ed70(2, 0);
            }
        }
        break;
    case 7:
        if (data_0211ecf0.f2c == 5) {
            if (data_0211ed70 != NULL) {
                data_0211ed70(5, 0);
            }
        }
        break;
    case 8:
        if (data_0211ed70 != NULL) {
            data_0211ed70(4, 0);
        }
        break;
    case 9:
        data_0211ecf0.f2c = 0;
        if (data_0211ed70 != NULL) {
            data_0211ed70(3, 0);
        }
        break;
    case 0:
    default:
        if (data_0211ed70 != NULL) {
            data_0211ed70(1, 0);
        }
        break;
    }
}

#pragma thumb reset
