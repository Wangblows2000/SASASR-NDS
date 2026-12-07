#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x73c];
    u32 f73c;
    u8 pad740[0x810 - 0x740];
    void *f810;
    void *f814;
} UnkStruct_0205aa78;

extern char data_02109e4c[];
extern char data_02109e54[];
extern char data_02109e60[];

s32 func_02059078(UnkStruct_0205aa78 *p, const char *s);
s32 func_02057010(const char *a, const char *b);
const char *func_02056d8c(UnkStruct_0205aa78 *p, s32 i);
void *func_020567ac(u32 size, u32 a, u32 b);
void *func_0205b998(void *o, u32 a, u32 b);
void *func_0205c434(void *o, u32 a, u32 b);
void func_0205b714(UnkStruct_0205aa78 *p);

s32 func_0205aa78(UnkStruct_0205aa78 *p, const char *s) {
    void *o;
    s32 r = func_02059078(p, s);
    if (r != 0) {
        return r;
    }
    if (func_02057010(s, data_02109e4c) == 0) {
        if (func_02057010(data_02109e54, func_02056d8c(p, -1)) == 0) {
            o = func_020567ac(0xdc, 1, 0);
            if (o != NULL) {
                o = func_0205b998(o, 0, p->f73c);
            }
            p->f810 = o;
        }
    } else if (func_02057010(s, data_02109e60) == 0) {
        o = func_020567ac(0xd0, 1, 0);
        if (o != NULL) {
            o = func_0205c434(o, 0, p->f73c);
        }
        p->f814 = o;
        func_0205b714(p);
    }
    return 0;
}

#pragma thumb reset
