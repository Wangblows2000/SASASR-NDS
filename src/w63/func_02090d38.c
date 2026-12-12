#include <nitro/types.h>
#include "w63/ctx450.h"

#pragma thumb on

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad8[0x86];
    char name[1];   /* 0x8e */
} UnkMsg_02090d38;

void func_02075024(void *id, u32 a, char *out);
void func_020a3244(void *conn, u32 id, const char *val);
BOOL func_02090a2c(void);
void func_020a31b0(void *conn, s32 a, u32 b, u32 c, void *fn, u32 d);
void func_020a3118(void *conn);
void func_02090bd8(void);
s32 func_020e3870(const char *a, const char *b);
void func_02075298(UnkSub_w63_02120450 *s, UnkId_w63 *id, s32 v);
void func_02090b90(void *fn, u32 v);
void func_02090a80(void *conn, void *m);

void func_02090d38(void *conn, UnkMsg_02090d38 *m) {
    char buf[21];
    char buf2[21];
    char buf3[21];

    if (m->f0 != 0) {
        return;
    }
    if (data_02120450->f4 == 3) {
        if (m->name[0] == 0) {
            func_02075024(&data_02120450->f1c->f4, data_02120450->fc, buf);
            func_020a3244(conn, 0x705, buf);
            if (func_02090a2c()) {
                return;
            }
            data_02120450->f4 = 4;
            func_020a31b0(conn, m->f4, 0, 0, func_02090d38, 0);
            if (func_02090a2c()) {
                return;
            }
        } else {
            func_020a3118(conn);
            func_02090bd8();
            data_02120450->f4 = 1;
        }
    } else if (data_02120450->f4 == 4) {
        func_02075024(&data_02120450->f1c->f4, data_02120450->fc, buf2);
        if (func_020e3870(m->name, buf2) == 0) {
            func_02075024(&data_02120450->f3c, data_02120450->fc, buf3);
            func_02075298(data_02120450->f1c, &data_02120450->f3c, m->f4);
            func_020a3118(conn);
            func_02090b90(func_02090a80, 2);
        } else {
            func_020a31b0(conn, m->f4, 0, 0, func_02090d38, 0);
            if (func_02090a2c()) {
                return;
            }
        }
    }
}

#pragma thumb reset
