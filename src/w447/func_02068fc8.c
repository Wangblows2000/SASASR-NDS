// flags: -O4,s -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
typedef struct {
    u32 attr01;
    u16 attr2;
    u16 attr3;
} UnkOam_02068fc8;
typedef struct {
    u32 f0;
    void *f4;
    void *f8;
} UnkRes_02068fc8;
extern u32 data_02113a80;
extern UnkOam_02068fc8 data_0211bb48[128];
extern UnkRes_02068fc8 data_0211bb34;
s32 func_020d83fc(void);
void func_020d8410(s32 x);
void func_020cfe80(void);
void func_020cfe70(void);
void func_020cfe10(void);
void func_020cfe20(void);
void func_020cfe90(void);
void func_020cfea0(void);
void func_020cfe30(void);
void func_020cfe50(void);
void func_020cfeb0(void);
void func_020cfed0(void);
void func_020cfc94(u32 x);
void func_020d4a48(u32 dma, u32 dst, u32 val, u32 size, BOOL f);
void func_020d003c(void);
void func_020d752c(void *p, u32 size);
void func_020cefd0(const void *src, u32 off, u32 size);
void func_020cfa30(u32 x);
void func_020cfb2c(u32 x);
void *func_020d014c(void);
void *func_020d015c(void);
void func_02037fe0(s32 x);
void func_02037ff8(void);
u32 func_020c0d70(u32 x);
u32 func_020c0f9c(s16 x);
void *func_02038338(u32 size);
void func_020c0d74(void *dst, u32 off, void *src, u32 size, BOOL f);
void func_020c0fa0(void *dst, void *src, u32 size, BOOL f);
#pragma thumb on
/* The parameters are not real: the only caller (func_02067bb8) passes nothing.
 * The dead write to the stack parameter p4 emits no code, but it makes CW
 * rematerialise constants (0x400 >> 2, 1 + 0xff) instead of sharing them in r4. */
void func_02068fc8(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4) {

    s32 irq;
    s32 i;
    s32 x;
    s32 y;
    s32 n;
    void *dst;
    u32 size;
    u32 len;
    u32 dma;
    *(u32 *)&p4 = 0;
    len = 0;
    irq = func_020d83fc();
    func_020cfe80();
    func_020cfe70();
    func_020cfe10();
    func_020cfe20();
    func_020cfe90();
    func_020cfea0();
    func_020cfe30();
    func_020cfe50();
    func_020cfeb0();
    func_020cfed0();
    func_020cfc94(0x1ff);
    dma = data_02113a80 > 3 ? (u32)-1 : data_02113a80;
    n = 0;
    func_020d4a48(dma, 0x06800000, 0, 0xa4000, TRUE);
    func_020d003c();
    func_020d8410(irq);
    *(vu32 *)0x04001000 = (*(vu32 *)0x04001000 & ~0x60) | 0x20;
    for (i = 0; i < 0x80; i++) {
        data_0211bb48[i].attr01 = 0;
        *(u32 *)&data_0211bb48[i].attr2 = 0;
    }
    for (y = 0; y < 0xc0; y += 0x40) {
        for (x = 0; x < 0x100; x += 0x40) {
            data_0211bb48[n].attr01 = ((u32)(x << 23) >> 7) | ((y & 0xff) | 0xc0000c00);
            data_0211bb48[n].attr2 = (u16)(0xf000 | ((x / 8) + (y / 8) * 32));
            n++;
        }
    }
    size = 0x400;
    func_020d752c(data_0211bb48, size);
    func_020cefd0(data_0211bb48, 0, size);
    func_020cfa30(3);
    func_020cfb2c(0x70);
    dst = func_020d014c();
    func_02037fe0(2);
    len = func_020c0d70(size >> 2);
    if (data_0211bb34.f8 == 0) {
        data_0211bb34.f8 = func_02038338(len);
    }
    func_020c0d74(dst, 0, data_0211bb34.f8, len, TRUE);
    dst = func_020d015c();
    len = func_020c0f9c(0x100);
    {
        void *buf = data_0211bb34.f4;
        if (buf == 0) {
            buf = func_02038338(len);
            data_0211bb34.f4 = buf;
        }
        func_020c0fa0(dst, buf, len, TRUE);
    }
    func_02037ff8();
}
#pragma thumb reset
