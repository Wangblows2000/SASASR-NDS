#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x2c];
    u16 f2c;    /* 0x2c */
    u8 w;       /* 0x2e */
    u8 h;       /* 0x2f */
} UnkSrc_0208d284;

extern void *func_0208c84c(void *obj, s32 idx);
extern void func_0208c858(void *obj, s32 idx, u32 mode, u32 aff);
extern void func_0208c8d8(void *obj, s32 idx, u32 mode, u32 pal);
extern void func_0208c9d8(void *obj, s32 idx, u32 prio);
extern void func_020c5278(void *oam, u8 w, u8 h, s32 a3, s32 a4, s32 a5, u16 a6, s32 a7);

void func_0208d284(UnkSrc_0208d284 *src, s32 a1, s32 a2, void *obj, u32 prio) {
    void *oam = func_0208c84c(obj, 0);
    func_0208c858(obj, -1, 0, 0);
    func_0208c8d8(obj, -1, 0, 0xf);
    func_0208c9d8(obj, -1, prio);
    func_020c5278(oam, src->w, src->h, a1, a2, 0, src->f2c, 2);
}

#pragma thumb reset
