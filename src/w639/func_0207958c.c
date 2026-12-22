// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on
#pragma opt_dead_assignments off

typedef struct {
    u8 pad0[0xc];
    u32 fc;
    u32 f10;
    u32 f14;
    u32 f18;
    u8 pad1c[0x38 - 0x1c];
    s32 f38;
    u8 pad3c[0x5c - 0x3c];
    u8 *f5c;
    u8 pad60[0x70 - 0x60];
    s32 f70;
} UnkStruct_0207958c_g;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} UnkStruct_0207958c_cfg;

typedef struct {
    u8 data[0x2c];
} UnkStruct_0207958c_alarm;

typedef struct {
    u8 data[0x20];
} UnkStruct_0207958c_tmp;

typedef struct {
    u32 len;
    u8 ssid[0x24];
    u8 bssid[6];
    u16 flag;
} UnkStruct_0207958c_ent;

typedef struct {
    s32 n;
    UnkStruct_0207958c_ent e[1];
} UnkStruct_0207958c_list;

extern UnkStruct_0207958c_g data_0211ecf0;
extern UnkStruct_0207958c_cfg data_0210d514;
extern u8 data_0211f200[];
extern u8 data_0211f1a0[];

void *func_0207bf34(u32 a, u32 size);
void func_0207bf58(void *p);
u32 func_0207bf18(void);
s32 func_02078d84(u32 a, u32 b, u32 c, u32 d);
void func_020d7ef0(void *alarm);
void func_020d7fc0(void *alarm, u64 tick, void (*handler)(void *), void *arg);
void func_020d8054(void *alarm);
void func_020d6ec8(u32 ms);
s32 func_020790c8(void);
s32 func_02078d40(u8 *bss, s32 n);
void *func_020e1294(void *dst, const void *src, u32 n);
BOOL func_020793c0(UnkStruct_0207958c_list *a, UnkStruct_0207958c_list *b, s32 *idx);
void func_020e37a0(u8 *dst, const u8 *src);
void func_0207bf9c(UnkStruct_0207958c_tmp *t);
void func_0207c198(void);
void func_02079130(void *arg);

s32 func_0207958c(void) {
    UnkStruct_0207958c_tmp tmp;
    UnkStruct_0207958c_alarm alarm;
    s32 idx;
    s32 i;
    s32 k;
    s32 j;
    u32 size;
    UnkStruct_0207958c_list *cur;
    UnkStruct_0207958c_list *prev;
    s32 ret;
    s32 run;
    s32 best;
    s32 msg;

    ret = -1;
    idx = 0;
    prev = NULL;
    size = data_0211ecf0.f70 * 0x30 + 0x34;
    cur = (UnkStruct_0207958c_list *)func_0207bf34(1, size);
    if (cur == NULL || (prev = (UnkStruct_0207958c_list *)func_0207bf34(1, size)) == NULL) {
        goto end;
    }
    for (i = 0; i < 30 && data_0211ecf0.f10 == 0; i++) {
        if (func_0207bf18() >= data_0210d514.fc) {
            break;
        }
        if (func_02078d84(0, 0, 0, 0x30bffe) == 0) {
            ret = -2;
            goto end;
        }
        func_020d7ef0(&alarm);
        func_020d7fc0(&alarm, 0xffb10, func_02079130, (void *)0x13);
        run = 1;
        best = 0;
        do {
            func_020d6ec8(10);
            if (func_0207bf18() >= data_0210d514.fc) {
                break;
            }
            if (data_0211ecf0.f10 != 0) {
                break;
            }
            while ((msg = func_020790c8()) != 0) {
                switch (msg) {
                case 19:
                    run = 0;
                    break;
                case 5: {
                    s32 n = func_02078d40(data_0211ecf0.f5c, data_0211ecf0.f70);
                    if (n > best) {
                        best = n;
                        func_020d8054(&alarm);
                        func_020d7fc0(&alarm, 0xffb10, func_02079130, (void *)0x13);
                    }
                    break;
                }
                case 10:
                    run = 0;
                    break;
                case 4:
                case 8:
                case 18:
                    break;
                case 1:
                case 2:
                case 3:
                case 6:
                case 7:
                case 9:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                case 17:
                default:
                    run = 0;
                    break;
                }
            }
        } while (run);
        func_020d8054(&alarm);
        while (func_020790c8() != 0) {
        }
        if (data_0211ecf0.f10 != 0) {
            break;
        }
        j = 0;
        if (best >= data_0211ecf0.f70) {
            ret = -6;
            goto end;
        }
        {
            u8 *bss = data_0211ecf0.f5c;
            k = 0;
            if (best > 0) {
                for (; k < best; k++) {
                    func_020e1294(cur->e[j].ssid, bss + 0xc, 0x20);
                    cur->e[j].len = *(u16 *)(bss + 0xa);
                    cur->e[j].ssid[*(u16 *)(bss + 0xa)] = 0;
                    cur->e[j].flag = (*(u16 *)(bss + 0x2c) & 0x10) ? 1 : 0;
                    {
                        u8 *d = cur->e[j].bssid;
                        d[0] = bss[4];
                        d[1] = bss[5];
                        d[2] = bss[6];
                        d[3] = bss[7];
                        d[4] = bss[8];
                        d[5] = bss[9];
                    }
                    bss += 0xc0;
                    j++;
                }
            }
        }
        cur->n = best;
        if (data_0211ecf0.f38 != 1 && func_020793c0(cur, prev, &idx)) {
            UnkStruct_0207958c_ent *e = &cur->e[idx];
            u8 *b;
            data_0211ecf0.f18 = idx;
            func_020e37a0(data_0211f200, e->ssid);
            b = e->bssid;
            data_0211f1a0[0] = b[0];
            data_0211f1a0[1] = b[1];
            data_0211f1a0[2] = b[2];
            data_0211f1a0[3] = b[3];
            data_0211f1a0[4] = b[4];
            data_0211f1a0[5] = b[5];
            func_0207bf9c(&tmp);
            break;
        }
        func_020e1294(prev, cur, size);
        data_0211ecf0.f38 = 2;
        func_0207c198();
    }
    if (i >= 30 || func_0207bf18() > data_0210d514.fc) {
        ret = -3;
    } else if (data_0211ecf0.f10 != 0) {
        ret = -8;
    } else {
        ret = 1;
    }
end:
    if (cur != NULL) {
        func_0207bf58(cur);
    }
    if (prev != NULL) {
        func_0207bf58(prev);
    }
    return ret;
}

#pragma thumb reset
