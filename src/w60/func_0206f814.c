#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;        /* 0x00 */
    u32 f4;        /* 0x04 */
    u32 f8;        /* 0x08 */
    u8 fc[0xa];    /* 0x0c */
    u8 f16[0x21];  /* 0x16 */
    u8 f37[6];     /* 0x37 */
} UnkStruct_0206f814;

void func_020d5174(void *p, s32 v, u32 n);
void func_020d5208(const void *src, void *dst, u32 n);
s32 func_0206f5d4(void);
u32 func_0206ef0c(void);
u32 func_020d83fc(void);
void func_020d8410(u32 e);
u8 *func_020b5b8c(void);
u8 *func_020b5bc0(u16 *len);
void func_020d74f4(void *p, u32 n);
BOOL func_0206ef2c(u8 *buf);
u32 func_0206ef60(void);

BOOL func_0206f814(UnkStruct_0206f814 *p) {
    u8 buf[10];
    u16 len;
    BOOL ret = FALSE;
    u32 en;
    u8 *src;

    func_020d5174(p, 0, 0x40);
    p->f4 = 0xff;
    if (func_0206f5d4() != 4) {
        return ret;
    }
    p->f0 = func_0206ef0c();
    if (p->f0 == 0xff || (s32)p->f0 > 0x63) {
        p->f0 = 0x63;
        return FALSE;
    }
    en = func_020d83fc();
    src = func_020b5b8c();
    func_020d74f4(src, 6);
    if (src == NULL) {
        func_020d8410(en);
        return ret;
    }
    func_020d5208(src, p->f37, 6);
    if (p->f0 <= 2) {
        src = func_020b5bc0(&len);
        func_020d74f4(src, 0x20);
        if (src == NULL) {
            func_020d8410(en);
            return ret;
        }
        func_020d5208(src, p->f16, len);
    }
    func_020d8410(en);
    if (func_0206ef2c(buf)) {
        s32 d = 0;
        u32 v;
        if (buf[0] >= '0' && buf[0] <= '9') {
            d = 1;
        }
        v = buf[0] - '0';
        if (d == 0) {
            v = 0xff;
        }
        p->f4 = v;
        func_020d5208(&buf[1], p->fc, 9);
    } else {
        p->f4 = 0xff;
    }
    p->f8 = func_0206ef60();
    return TRUE;
}

#pragma thumb reset
