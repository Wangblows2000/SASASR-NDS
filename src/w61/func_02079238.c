// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x10];
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1c;
    u32 f20;
    u32 f24;
    u8 pad28[0x34];
    u8 *f5c;
} UnkStruct_0211ecf0;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} UnkStruct_0210d514;

typedef struct {
    u8 data[0x2c];
} UnkStruct_02079238_alarm;

extern UnkStruct_0211ecf0 data_0211ecf0;
extern UnkStruct_0210d514 data_0210d514;
extern u8 data_0210d528[];

void func_020d7ef0(void *alarm);
void func_020d7fc0(void *alarm, u64 tick, void (*handler)(void *), void *arg);
void func_020d8054(void *alarm);
void func_020d6ec8(u32 ms);
s32 func_02078efc(u8 *buf, s32 a, u32 size);
u32 func_0207bf18(void);
s32 func_020790c8(void);
s32 func_020b8d18(void *p);
void func_02079130(void *arg);

s32 func_02079238(void) {
    UnkStruct_02079238_alarm alarm;
    s32 run = 1;
    s32 ret = -2;
    u8 *buf;
    s32 msg;

    buf = data_0211ecf0.f5c + data_0211ecf0.f18 * 0xc0;
    if (buf == NULL) {
        return 0;
    }
    if (func_02078efc(buf, 0, 0x30000) == 0) {
        return -2;
    }
    func_020d7ef0(&alarm);
    func_020d7fc0(&alarm, 0x3fec42, func_02079130, (void *)0x12);
    do {
        if (func_0207bf18() >= data_0210d514.fc) {
            ret = -3;
            break;
        }
        if (data_0211ecf0.f10 != 0) {
            ret = -8;
            break;
        }
        func_020d6ec8(10);
        while ((msg = func_020790c8()) != 0) {
            switch (msg) {
            case 12:
                run = 0;
                ret = 1;
                break;
            case 13:
                if (data_0211ecf0.f10 != 0) {
                    run = 0;
                    ret = -8;
                } else if (func_02078efc(buf, 0, 0x30000) == 0) {
                    return ret;
                }
                break;
            case 4:
            case 5:
            case 18:
            case 19:
                break;
            default:
                run = 0;
                break;
            }
        }
    } while (run != 0);
    func_020d8054(&alarm);
    while (func_020790c8() != 0) {
    }
    if (ret > 0) {
        data_0211ecf0.f20 = 1;
        if (func_020b8d18(data_0210d528) < 0) {
            ret = -2;
        } else {
            data_0211ecf0.f24 = 1;
        }
    }
    return ret;
}

#pragma thumb reset
