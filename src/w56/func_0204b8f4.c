#include <nitro/types.h>

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
} UnkEnt_0204b8f4;

extern UnkEnt_0204b8f4 data_021184c8[1];
extern UnkEnt_0204b8f4 data_021184cc[1];
extern UnkEnt_0204b8f4 data_021184d0[1];
extern UnkEnt_0204b8f4 data_021184d4[1];
extern u8 data_02118c80[];
extern void *data_02115168;
u32 func_020e378c(const char *s);
u32 func_02060de8(const char *s, u32 len, u32 poly);
BOOL func_020655c8(void *, s32);
void func_02065740(void *, s32 *);
void func_0203800c(s32);
void func_02037fe0(s32);
void func_02037ff8(void);
s32 func_0203b3e8(void *);
s32 func_02065490(void *, const char *, s32);

#pragma thumb on
BOOL func_0204b8f4(const char *name, s32 mode) {
    u32 h = func_02060de8(name, func_020e378c(name), 0x04c11db7);
    s32 i;
    if (mode == 1) {
        UnkEnt_0204b8f4 *e = data_021184c8;
        if (e->f8 == 1 && e->fc != 0 && func_020655c8(data_02118c80, e->fc)) {
            func_02065740(data_02118c80, &e->fc);
            e->fc = 0;
            e->f0 = 0;
            e->f4 = 0;
            e->f8 = 0;
        }
        func_0203800c(1);
    }
    for (i = 0; i < 1; i++) {
        if (h == data_021184c8[i].f0) {
            return FALSE;
        }
    }
    for (i = 0; i < 1; i++) {
        if (data_021184c8[i].f0 == 0) {
            func_02037fe0(mode);
            data_021184c8[i].f0 = h;
            data_021184cc[i].f0 = 0;
            data_021184d0[i].f0 = mode;
            data_021184d4[i].f0 = func_02065490(data_02118c80, name, func_0203b3e8(data_02115168));
            func_020655c8(data_02118c80, data_021184d4[i].f0);
            data_021184cc[i].f0 = 1;
            func_02037ff8();
            return TRUE;
        }
    }
    return FALSE;
}
#pragma thumb reset
