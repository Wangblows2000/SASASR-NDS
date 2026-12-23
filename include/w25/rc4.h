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

void AOSS_Rc4Init(W25Rc4 *c, const u8 *key, u32 keylen, u32 n);
void AOSS_Rc4Crypt(W25Rc4 *c, u8 *out, const u8 *in, u32 len);
u8 AOSS_Rc4NextByte(W25Rc4 *c);
u8 AOSS_CalcChecksum(const u8 *p, u32 len);
void *AOSS_Alloc(u32 size);
void AOSS_Free(void *p);
void AOSS_SetError(s32 code);

#ifdef __cplusplus
}
#endif

#endif
