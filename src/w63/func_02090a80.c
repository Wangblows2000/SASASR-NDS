#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad[0x1c];
    s32 f1c;
} UnkSub_02090a80;

typedef struct {
    u32 f0;
    s32 f4;
    u8 pad8[0xc];
    void (*f14)(u32 a, s32 b, u32 c);
    u32 f18;
    UnkSub_02090a80 *f1c;
    u8 pad20[0x10];
    u32 f30;
} UnkStruct_02120450;

typedef struct {
    s32 f0;
    s32 f4;
} UnkMsg_02090a80;

extern UnkStruct_02120450 *data_02120450;
extern char data_0210ebbc[];

u32 func_020759a8(void);
u64 func_020759a0(void);
s32 func_020d683c(char *dst, u32 n, const char *fmt, ...);
void func_020a3244(void *conn, u32 id, const char *val);
BOOL func_02090a2c(void);
u64 func_02071c24(void);
void func_02074fe0(u64 v, u32 base, char *out);
char *func_020759b0(void);
void func_02094480(u32 v);
BOOL func_02091990(void);
void func_02099ed4(s32 v);
void func_02099ee8(void);
void func_020909c0(u32 a, s32 b);
void func_020a31b0(void *conn, s32 a, u32 b, u32 c, void *fn, u32 d);
void func_02090d38(void);

void func_02090a80(void *conn, UnkMsg_02090a80 *m) {
    char buf[31];
    char buf2[51];

    data_02120450->f30 = 0;
    func_020d683c(buf, 0x1f, data_0210ebbc, func_020759a8(), func_020759a0());
    func_020a3244(conn, 0x704, buf);
    if (func_02090a2c()) {
        return;
    }
    func_02074fe0(func_02071c24(), 0x2b, buf2);
    func_020a3244(conn, 0x717, buf2);
    if (func_02090a2c()) {
        return;
    }
    func_020a3244(conn, 0x708, func_020759b0());
    if (func_02090a2c()) {
        return;
    }
    if (m->f0 == 0) {
    if (data_02120450->f4 == 2) {
        if (data_02120450->f1c->f1c == m->f4) {
            data_02120450->f4 = 5;
            func_02094480(1);
            if (func_02090a2c()) {
                return;
            }
            data_02120450->f14(0, m->f4, data_02120450->f18);
            if (func_02091990()) {
                return;
            }
            func_02099ed4(m->f4);
            func_02099ee8();
        } else {
            func_020909c0(6, -60000);
        }
    } else if (data_02120450->f4 == 3) {
        func_020a31b0(conn, m->f4, 0, 0, func_02090d38, 0);
        if (func_02090a2c()) {
            return;
        }
    }
    } else {
        func_02090a2c();
    }
}

#pragma thumb reset
