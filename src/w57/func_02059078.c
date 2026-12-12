#include <nitro/types.h>

typedef struct {
    u8 pad0[0x73c];
    void *f73c;
    u8 pad740[0xc0];
    void *f800;
    void *f804;
    void *f808;
    void *f80c;
} UnkStruct_02059078;

extern char data_02109754[];
extern char data_02109764[];
extern char data_02109770[];
extern char data_02109780[];
extern char data_02109790[];
extern char data_0210979c[];
s32 func_02056da8(UnkStruct_02059078 *o, const char *name);
s32 func_02057010(const char *a, const char *b);
void *func_020567ac(u32 size, u32 n, u32 flag);
void *func_02058e10(void *p, s32 a, void *b);
void *func_02058d80(void *p, s32 a);

#pragma thumb on
s32 func_02059078(UnkStruct_02059078 *o, const char *name)
{
    s32 r = func_02056da8(o, name);
    if (r != 0) {
        return r;
    }
    if (func_02057010(name, data_02109754) == 0) {
    } else if (func_02057010(name, data_02109764) == 0) {
    } else if (func_02057010(name, data_02109770) == 0) {
        void *p = func_020567ac(0x8c, 1, 0);
        if (p != NULL) {
            p = func_02058e10(p, 0, o->f73c);
        }
        o->f800 = p;
    } else if (func_02057010(name, data_02109780) == 0) {
        void *p = func_020567ac(0x8c, 1, 0);
        if (p != NULL) {
            p = func_02058e10(p, 0, o->f73c);
        }
        o->f804 = p;
    } else if (func_02057010(name, data_02109790) == 0) {
        void *p = func_020567ac(0x8c, 1, 0);
        if (p != NULL) {
            p = func_02058e10(p, 0, o->f73c);
        }
        o->f808 = p;
    } else if (func_02057010(name, data_0210979c) == 0) {
        void *p = func_020567ac(0x60, 1, 0);
        if (p != NULL) {
            p = func_02058d80(p, 0);
        }
        o->f80c = p;
    }
    return 0;
}
#pragma thumb reset
