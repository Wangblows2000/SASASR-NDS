#ifndef W25_RC4_H
#define W25_RC4_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u32 i;
    u32 j;
    u8 *s;
    u32 n;
} W25Rc4;

void func_02077894(W25Rc4 *c, const u8 *key, u32 keylen, u32 n);
void func_020778f8(W25Rc4 *c, u8 *out, const u8 *in, u32 len);
u8 func_02077924(W25Rc4 *c);
u8 func_02077964(const u8 *p, u32 len);
void *func_02075b44(u32 size);
void func_02075b54(void *p);
void func_02076708(s32 code);

#ifdef __cplusplus
}
#endif

#endif
