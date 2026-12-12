// cc: 2.0/sp2p3
#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *(*alloc)(u32 size);
    u32 f4;
    void *buf;
    void (*free)(void *p);
} UnkStruct_0211eb40;

typedef struct {
    u8 data[0x54];
} UnkStruct_0207800c_ent;

typedef struct {
    s32 count;
    UnkStruct_0207800c_ent ent[1];
} UnkStruct_0207800c;

typedef struct {
    u8 data[0x2c];
} UnkStruct_0207800c_alarm;

extern UnkStruct_0211eb40 data_0211eb40;
extern u8 data_0211eb60[];

BOOL func_020d7188(void *mq, void *msg, s32 flags);
void func_020d7ef0(void *alarm);
void func_020d7fc0(void *alarm, u64 tick, void (*handler)(void *), void *arg);
void func_020d8054(void *alarm);
s32 func_020786d4(s32 a, s32 b, s32 c, u32 d);
s32 func_02078690(u8 *buf, s32 max);
s32 func_020787c4(void);
void func_02077d90(u8 *src, UnkStruct_0207800c_ent *dst);
void func_02077e64(void *arg);

s32 func_0207800c(UnkStruct_0207800c **out) {
    UnkStruct_0207800c_alarm alarm;
    u32 msg;
    s32 ret = -1;
    s32 more = 1;
    u8 *work;
    u8 *buf;
    s32 started = 0;
    s32 count = 0;
    s32 wait = 0;
    UnkStruct_0207800c *p;
    s32 i;

    if (data_0211eb40.alloc == NULL || data_0211eb40.free == NULL) {
        return -1;
    }
    buf = data_0211eb40.alloc(0x3000);
    if (buf == NULL) {
        return -1;
    }
    work = buf;
    if (func_020786d4(0, 0, 0, 0x30bffe) == 0) {
        goto end;
    }
    func_020d7ef0(&alarm);
    func_020d7fc0(&alarm, 0x3fec42, func_02077e64, (void *)0x13);
    do {
        func_020d7188(data_0211eb60, &msg, 1);
        switch (msg) {
        case 4:
        case 8:
        case 18:
            break;
        case 19:
            if (started == 0) {
                if (wait != 0) {
                    count = func_02078690(buf, 0x40);
                }
                if (func_020787c4() == 0) {
                    goto cleanup;
                }
                started = 1;
            }
            break;
        case 5:
            if (started == 0) {
                if (wait < 8) {
                    wait++;
                } else {
                    count = func_02078690(buf, 0x40);
                    if (func_020787c4() == 0) {
                        goto cleanup;
                    }
                    started = 1;
                }
            }
            break;
        case 10:
            more = 0;
            ret = 0;
            break;
        case 0: case 1: case 2: case 3: case 6: case 7: case 9:
        case 11: case 12: case 13: case 14: case 15: case 16: case 17:
        default:
            goto cleanup;
        }
    } while (more != 0);
    if (count != 0) {
        p = data_0211eb40.alloc(sizeof(UnkStruct_0207800c) + (count - 1) * sizeof(UnkStruct_0207800c_ent));
        if (p == NULL) {
            goto cleanup;
        }
    } else {
        p = data_0211eb40.alloc(sizeof(UnkStruct_0207800c));
        if (p == NULL) {
            goto cleanup;
        }
    }
    *out = p;
    p->count = count;
    for (i = 0; i < count; i++) {
        func_02077d90(buf, &p->ent[i]);
        buf += 0xc0;
    }
cleanup:
    func_020d8054(&alarm);
    while (func_020d7188(data_0211eb60, &msg, 0) == 1) {
    }
end:
    data_0211eb40.free(work);
    return ret;
}

#pragma thumb reset
