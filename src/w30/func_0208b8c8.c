#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x648];
    u16 f648;           /* 0x648 */
    u16 f64a;           /* 0x64a */
    u8 f64c[0xa90 - 0x64c];
    u8 fa90;            /* 0xa90 */
    u8 fa91;            /* 0xa91 */
    u8 fa92;            /* 0xa92 */
    u8 pada93[0xa9c - 0xa93];
    u32 fa9c;           /* 0xa9c */
    u8 padaa0[4];
    u32 faa4;           /* 0xaa4 */
    u8 padaa8[0xab4 - 0xaa8];
    u32 fab4[6];        /* 0xab4 */
    u8 facc;            /* 0xacc */
    u8 padacd[0xb00 - 0xacd];
    u8 fb00[1];         /* 0xb00 */
} UnkWork_02120388;

typedef struct {
    u32 v[6];
    u8 b18;
} UnkParam_0208b8c8;

extern UnkWork_02120388 *data_02120388;
extern void func_0208a548(void *p);
extern void func_0208c0fc(void);
extern void func_020d7dd8(void);
extern void func_02073f64(void *p);
extern u32 func_02088fcc(void);

void func_0208b8c8(UnkWork_02120388 *work, const UnkParam_0208b8c8 *param) {
    data_02120388 = work;
    func_0208a548(work->fb00);
    data_02120388->f648 = 0;
    data_02120388->f64a = 0;
    data_02120388->fa90 = 1;
    data_02120388->fa91 = 1;
    data_02120388->fa9c = 0;
    func_0208c0fc();
    data_02120388->fab4[0] = param->v[0];
    data_02120388->fab4[1] = param->v[1];
    data_02120388->fab4[2] = param->v[2];
    data_02120388->fab4[3] = param->v[3];
    data_02120388->fab4[4] = param->v[4];
    data_02120388->fab4[5] = param->v[5];
    data_02120388->fa92 = param->b18;
    data_02120388->facc = 2;
    func_020d7dd8();
    func_02073f64(data_02120388->f64c);
    func_020d7dd8();
    data_02120388->faa4 = func_02088fcc();
}

#pragma thumb reset
