#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char c[0x100];
} Buf_020ac3b4;

typedef struct {
    u8 pad0[0x20];
    s32 sel;
} State_020ac3b4;

extern const Buf_020ac3b4 data_020fdfe4;
extern State_020ac3b4 data_02121050;
extern char data_0211166c[];
extern char data_0212128c[2][0x100];

char *func_020e384c(char *dst, const char *src);
char *func_020e3a28(const char *s, const char *sub);
u32 func_020e378c(const char *s);

char *func_020ac3b4(const char *s, const char *key) {
    Buf_020ac3b4 b = data_020fdfe4;
    char *f;
    char *d;
    s32 i;
    data_02121050.sel ^= 1;
    func_020e384c(b.c, key);
    func_020e384c(b.c, data_0211166c);
    f = func_020e3a28(s, b.c);
    if (f == 0) {
        return 0;
    }
    f += func_020e378c(b.c);
    i = data_02121050.sel;
    d = data_0212128c[i];
    while (*f != 0 && *f != '\\') {
        *d++ = *f++;
    }
    *d = 0;
    return data_0212128c[i];
}

#pragma thumb reset
