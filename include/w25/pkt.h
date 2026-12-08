#ifndef W25_PKT_H
#define W25_PKT_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 type;
    u8 pad1;
    u16 f2;
    u32 f4;
} W25PktBody;

typedef struct {
    u16 f0;
    u8 pad2[4];
    u16 f6;
    u8 pad8[7];
    u8 fF;
    u8 f10[8];
    W25PktBody body;
} W25PktHdr;

typedef struct {
    u8 pad0[0xc];
    W25PktHdr h;
} W25Pkt;

u16 func_02077ce0(u16 v);
u16 func_02077ca0(u16 v);
u32 func_02077cb8(u32 v);
u32 func_02077cf8(const char *s);
void func_02077bc4(void *dst, const void *src, u32 n);

#ifdef __cplusplus
}
#endif

#endif
