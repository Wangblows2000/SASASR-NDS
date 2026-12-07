/* w14: per-player record returned by func_0204ac08(data_02118478, idx, 1). */
#ifndef W14_PLAYER_H
#define W14_PLAYER_H

#include <nitro/types.h>

typedef struct {
    u8 pad0[5];
    u8 f5; /* bit7: set, bits0-6: value */
    u8 f6;
    u8 f7;
    u8 f8;
    u8 f9_b01 : 2;
    u8 f9_b2 : 1;
    u8 f9_hi : 5;
    u8 fa_b0 : 1;
    u8 fa_b1 : 1;
    u8 fa_b2 : 1;
    u8 fa_b3 : 1;
    u8 fa_b45 : 2;
    u8 fa_hi : 2;
} UnkPlayer_w14;

/* 8-byte value object passed to func_0206c61c, destroyed by func_0206c784. */
typedef struct {
    s32 val;
    s32 type;
} UnkVal_w14;

typedef struct {
    u8 pad0[8];
    u8 *f8;   /* argument types */
    s32 *fc;  /* argument values */
    s32 f10;
    u8 f14[1];
} UnkReq_w14;

#ifdef __cplusplus
extern "C" {
#endif
extern void *data_027e018c;
extern void *data_02118478;
void *func_02043154(void *);
u32 func_02041f94(void *);
BOOL func_02041f6c(void *, u32);
UnkPlayer_w14 *func_0204ac08(void *, u32, s32);
void func_0206c61c(void *, UnkVal_w14 *);
void func_0206c650(void *, s32);
void func_0206c784(UnkVal_w14 *);
UnkVal_w14 *func_0206cf10(void *, UnkVal_w14 *, s32);
s32 func_0206a0a0(UnkVal_w14 *);
void func_0206cf2c(void *, UnkVal_w14 *, s32, UnkVal_w14 *);
extern u8 data_0210afe0[];
#ifdef __cplusplus
}
#endif

#endif
