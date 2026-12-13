#include <nitro/types.h>

typedef struct {
    u32 f0;
    u8 *ctx;
    s32 f8;
} UnkMod_02071758;

extern UnkMod_02071758 data_0211bf84;
extern s32 data_0212ce24;
extern char data_0210c100[];
extern char data_0210c108[];
extern char data_0210c114[];
extern char data_0210c120[];
extern char data_0210c128[];
extern char data_0210c130[];
extern char data_0210c13c[];
extern char data_0210c148[];

#define CTX (data_0211bf84.ctx)
#define CU32(o) (*(u32 *)(CTX + (o)))
#define CS32(o) (*(s32 *)(CTX + (o)))

char *func_02072cf4(u32 h, const char *key);
void func_020759e0(void *p);
s32 func_020e49ac(const char *s);
s32 func_02072d2c(u32 h, const char *key, char *buf, u32 len);
s32 func_02072d60(u32 h, const char *key, char *buf, u32 len);
s32 func_020e46cc(const char *s, char **end, s32 base);
u32 func_020e378c(const char *s);

#pragma thumb on
s32 func_02071758(void) {
    char *p = NULL;
    s32 n;
    p = func_02072cf4(CU32(0x1314), data_0210c100);
    if (p != NULL) {
        func_020759e0(p);
    }
    p = NULL;
    data_0212ce24 = 0;
    n = func_020e49ac(func_02072cf4(CU32(0x1314), data_0210c108));
    if (data_0212ce24 == 0x22) {
        CS32(0x1008) = 0x4e85;
        return 0xc;
    }
    if (n != 200) {
        CS32(0x1008) = n + 0x59d8;
        return 0x12;
    }
    if (func_02072d2c(CU32(0x1314), data_0210c114, (char *)CTX + 0x100c, 4) <= 0) {
        CS32(0x1008) = 0x4e85;
        return 0xe;
    }
    n = func_020e46cc((char *)CTX + 0x100c, &p, 10);
    if (p != (char *)CTX + 0x100c + func_020e378c((char *)CTX + 0x100c)) {
        CS32(0x1008) = 0x4e85;
        return 0xc;
    }
    CS32(0x1008) = n + 0x4e20;
    if (n < 100) {
        CTX[0x1052] = 0;
        CTX[0x101f] = 0;
        CTX[0x117f] = 0;
        CTX[0x1010] = 0;
        CTX[0x1188] = 0;
        func_02072d2c(CU32(0x1314), data_0210c120, (char *)CTX + 0x1052, 0x12d);
        func_02072d2c(CU32(0x1314), data_0210c128, (char *)CTX + 0x101f, 0x33);
        func_02072d2c(CU32(0x1314), data_0210c130, (char *)CTX + 0x117f, 9);
        func_02072d2c(CU32(0x1314), data_0210c13c, (char *)CTX + 0x1010, 0xf);
        func_02072d60(CU32(0x1314), data_0210c148, (char *)CTX + 0x1188, 0x41);
        CTX[0x11b3] = 0;
        if (n != 40) {
            data_0211bf84.f8 = 1;
        } else {
            data_0211bf84.f8 = 2;
        }
    }
    return 0;
}
#pragma thumb reset
