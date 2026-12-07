#include <nitro/types.h>

#pragma thumb on

typedef struct UnkObj_02055fc4 {
    u8 pad0[4];
    s32 f4;        /* 0x04 */
    s32 f8;        /* 0x08 */
    u8 padc[0x1c];
    s32 f28;       /* 0x28 */
    s32 f2c;       /* 0x2c */
    u8 f30;        /* 0x30 */
} UnkObj_02055fc4;

extern char data_02109094[];
extern u8 data_02118aec[];
void func_02056ff4(char *buf, s32 size, const char *fmt, ...);
s32 func_0205e9f0(char *buf, s32 *a, s32 *b, u8 *c, s32 size, s32 *d, s32 *e);
s32 func_02056eac(UnkObj_02055fc4 *o, u8 *c, s32 a, s32 b, u8 d);

s32 func_02055fc4(UnkObj_02055fc4 *o, s32 id, s32 a, s32 b, u8 d) {
    char buf[0x80];
    if (id == 0) {
        return 1;
    }
    func_02056ff4(buf, 0x80, data_02109094, data_02118aec, id);
    if (func_0205e9f0(buf, &o->f28, &o->f2c, &o->f30, 0x80, &o->f8, &o->f4) == 1) {
        o->f28 = 0;
        o->f2c = 0;
        o->f30 = 0;
        return 1;
    }
    return func_02056eac(o, &o->f30, a, b, d);
}

#pragma thumb reset
