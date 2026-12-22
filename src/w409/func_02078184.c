// cc: 2.0/sp2p3
// flags: -O2,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
// bss: 0x0211eb80-0x0211ec40
#include <nitro/types.h>

#pragma thumb on
#pragma opt_propagation off
#pragma opt_dead_assignments off

typedef struct {
    u32 len;
    u8 ssid[0x20];
    u32 f24;
    u32 keylen;
    u8 key[0x20];
} UnkStruct_02078184;

typedef struct {
    u8 type;
    u8 idx;
    u8 key[4][0x14];
    u8 rest[0xe];
} UnkStruct_0211ec40;

typedef struct {
    u8 pad[0xa];
    u16 n;
    u8 rest[0xb4];
} UnkStruct_0211eb80;

typedef struct {
    u8 data[0x2c];
} OSAlarm_;

extern UnkStruct_0211ec40 data_0211ec40;
UnkStruct_0211eb80 data_0211eb80 = {0};
extern u8 data_0211eb60[];

void func_020d5174(void *dst, s32 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
void func_020b56e8(void);
BOOL func_020786d4(u8 *bssid, u8 *ssid, s32 len, u32 d);
void func_020d7ef0(void *alarm);
void func_020d7fc0(void *alarm, u64 tick, void (*handler)(s32), s32 arg);
void func_020d8054(void *alarm);
BOOL func_020d7188(void *mq, void *msg, s32 flags);
s32 func_02078690(void *buf, s32 max);
void func_02077e1c(void *p0, void *p1);
BOOL func_02078890(const void *cfg, const void *opt, u32 arg);
void func_02077e40(void *p0, void *p1, s32 p2);
void func_02077e64(s32 p0);

s32 func_02078184(UnkStruct_02078184 *p, void *out) {
    OSAlarm_ alarm;
    s32 msg;
    s32 result;
    s32 retry;
    BOOL loop;
    BOOL connected;
    u32 mode;
    s32 i;

    loop = TRUE;
    result = -1;
    connected = FALSE;
    if (p->f24 == 0) {
        mode = 0x80000;
    } else if (p->f24 == 1) {
        mode = 0xc0000;
    }
    mode |= 0x30000;
    func_020d5174(&data_0211ec40, 0, 0x60);
    if (p->keylen == 5) {
        data_0211ec40.type = 1;
    } else if (p->keylen == 13) {
        data_0211ec40.type = 2;
    } else if (p->keylen == 16) {
        data_0211ec40.type = 3;
    } else {
        return -1;
    }
    {
        UnkStruct_0211ec40 *w = &data_0211ec40;
        w->idx = connected;
        func_020d5208(p->key, (u8 *)w + (connected * 0x14 + 2), p->keylen);
    }
    func_020b56e8();
    if (func_020786d4(NULL, p->ssid, p->len, 0x30bffe) != 0) {
        retry = 0;
        func_020d7ef0(&alarm);
        func_020d7fc0(&alarm, 0x3fec42, func_02077e64, 0x12);
        while (loop) {
            func_020d7188(data_0211eb60, &msg, 1);
            switch (msg) {
            case 18:
                if (!connected) {
                    loop = FALSE;
                }
                break;
            case 19:
                i = 0;
                break;
            case 4:
            case 8:
                break;
            case 5:
                if (!connected) {
                    func_020d8054(&alarm);
                    if (func_02078690(&data_0211eb80, 1) != 1) {
                        loop = FALSE;
                    } else {
                        func_02077e1c(p, &data_0211eb80);
                        for (i = 0; i < data_0211eb80.n; i++) {
                        }
                        if (func_02078890(&data_0211eb80, &data_0211ec40, mode) == 0) {
                            loop = FALSE;
                        } else {
                            connected = TRUE;
                        }
                    }
                }
                break;
            case 10:
                func_02077e1c(p, &data_0211eb80);
                if (func_02078890(&data_0211eb80, &data_0211ec40, mode) == 0) {
                    loop = FALSE;
                }
                break;
            case 12:
                loop = FALSE;
                result = 0;
                break;
            case 13:
                if (++retry < 3) {
                    if (func_02078890(&data_0211eb80, &data_0211ec40, mode) == 0) {
                        loop = FALSE;
                    }
                } else {
                    loop = FALSE;
                }
                break;
            default:
                loop = FALSE;
                break;
            }
        }
        func_020d8054(&alarm);
        while (func_020d7188(data_0211eb60, &msg, 0) == 1) {
        }
    }
    func_02077e40(out, &data_0211eb80, result == 0 ? 1 : 0);
    return result;
}

#pragma thumb reset
