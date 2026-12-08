#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 v[2];
} UnkTab_020fda14;

typedef struct {
    u32 attr01;
    u16 attr2;
} UnkOam_02082b54;

typedef struct {
    void *win;              /* 0x00 */
    UnkOam_02082b54 *oam;   /* 0x04 */
    u8 f8[0x21];            /* 0x08 */
    u8 f29;                 /* 0x29 */
    u8 pad2a[2];
} UnkObj_02120300;

extern UnkTab_020fda14 data_020fda14;
extern UnkObj_02120300 *data_02120300;
void *func_0208d638(u32 size, u32 align);
void func_0207f15c(s32 *out, s32 *out2);
void func_02088b68(void *p);
u8 func_0208e058(void *p, s32 n);
void func_02082c14(void);
void func_0207cae0(s32 a);
void func_0207c708(s32 a, s32 b, s32 c);
void func_0207c818(s32 a);
void *func_0208cf4c(s32 a, s32 b);
UnkOam_02082b54 *func_0208cac0(s32 a, s32 b);
void func_02083064(void);
void func_02082fd4(void);
void func_0207f11c(void (*cb)(void));
void func_02082c94(void);

void func_02082b54(void) {
    s32 idx;
    s32 mode;
    UnkTab_020fda14 tab = data_020fda14;
    data_02120300 = func_0208d638(sizeof(UnkObj_02120300), 4);
    func_0207f15c(&idx, &mode);
    if (idx == 0) {
        func_02088b68(data_02120300->f8);
        data_02120300->f29 = func_0208e058(data_02120300->f8, 0x20);
    }
    func_02082c14();
    func_0207cae0(idx + 9);
    if (mode == 1) {
        func_0207c708(0x35, -1, 0);
    } else {
        func_0207c708(tab.v[idx], -1, 0);
    }
    func_0207c818(2);
    data_02120300->win = func_0208cf4c(0, 0);
    data_02120300->oam = func_0208cac0(0, 0x3e);
    data_02120300->oam->attr2 = (data_02120300->oam->attr2 & ~0xc00) | (3 << 10);
    func_02083064();
    func_02082fd4();
    func_0207f11c(func_02082c94);
}

#pragma thumb reset
