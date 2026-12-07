#include <nitro/types.h>

typedef struct {
    u8 pad0[0x16c];
    void *f16c;
    u8 f170[0xa0];
    u8 f210[4];
    void *f214;
    u8 pad218[2];
    u8 f21a;
} UnkStruct_02059adc;

extern u8 data_02118b44;
extern char data_02109a8c[];
extern char data_02109a9c[];
extern char data_02109ab8[];
void func_020c6738(s32 a);
void func_020c78cc(void *p);
void *func_020c7880(void *p, s32 size);
BOOL func_020c72b8(void *p, const char *s, void *buf, s32 n);
BOOL func_020c7f68(void *p);
BOOL func_020c7a00(void *a, void *p);
void func_020c6764(void *p);
BOOL func_020c7fc4(void *p, void *a);
void func_02028d7c(const char *fmt, ...);

#pragma thumb on
s32 func_02059adc(UnkStruct_02059adc *o, void *a) {
    func_020c6738(0);
    if (data_02118b44) {
        func_020c78cc(o->f16c);
        data_02118b44 = 0;
    }
    o->f16c = func_020c7880(o->f214, 0x20800);
    data_02118b44 = 1;
    o->f21a = 0;
    if (func_020c72b8(o->f170, data_02109a8c, o->f16c, 0) && func_020c7f68(o->f16c)) {
        if (!func_020c7a00(a, o->f16c)) {
            func_02028d7c(data_02109a9c);
        }
        func_020c6764(o->f210);
        if (!func_020c7fc4(o->f210, a)) {
            func_02028d7c(data_02109ab8);
        }
    }
    return 0;
}
#pragma thumb reset
