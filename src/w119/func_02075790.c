#include <nitro/types.h>

#pragma thumb on

typedef struct {
    char s[0x13];
} W60Str13_02075790;

typedef struct {
    char s[0x1e];
} W60Str1e_02075790;

extern u32 data_0211dd48;
extern char data_0212108c[];
extern u8 data_02111628[];
extern W60Str13_02075790 data_0210d3b4;
extern W60Str1e_02075790 data_0210d3c8;

void func_020758b4(u32 a, u32 b);
void func_020d7d48(void);
void func_020d7ec0(void);
void func_020d89f8(void);
void *func_020758c0(s32 a, u32 size);
s32 func_02074578(void);
BOOL func_02074cd8(void);
void func_02074b18(void *buf);
void func_020758ec(s32 a, void *buf, u32 c);
void func_02071a84(u32 a);
void func_0209c668(void *a, void *b, void *c, void *d);
char *func_020e37a0(char *d, const char *s);
void func_02075888(s32 a);
void func_02075964(void);
void func_02075970(void);
void func_02075984(void);
void func_02075994(void);

s32 func_02075790(u32 a, const char *name, u32 c, u32 d, u32 e) {
    s32 r;
    void *buf;
    s32 ret;
    BOOL done;
    done = FALSE;

    func_020758b4(d, e);
    func_020d7d48();
    func_020d7ec0();
    func_020d89f8();
    buf = func_020758c0(2, 0x700);
    if (buf == NULL) {
        return 4;
    }
    r = func_02074578();
    if (func_02074cd8()) {
        func_02074b18(buf);
        done = TRUE;
    }
    func_020758ec(2, buf, 0);
    ret = 2;
    if (r < 0) {
        if (!done) {
            ret = 3;
        }
    } else {
        ret = 1;
        if (!done) {
            ret = 0;
        }
    }
    func_02071a84(a);
    data_0211dd48 = c;
    func_0209c668(func_02075964, func_02075984, func_02075970, func_02075994);
    if (name != NULL) {
        func_020e37a0(data_0212108c, name);
    }
    if (a == 0) {
        { u8 *d = data_02111628; const u8 *s = (const u8 *)&data_0210d3b4; u32 n = 0x13; do { *d++ = *s++; } while (--n); }
    } else {
        { u8 *d = data_02111628; const u8 *s = (const u8 *)&data_0210d3c8; u32 n = 0x1e; do { *d++ = *s++; } while (--n); }
    }
    func_02075888(1);
    return ret;
}

#pragma thumb reset
