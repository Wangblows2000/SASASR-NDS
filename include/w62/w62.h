#ifndef W62_H
#define W62_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
} W62Oam;

void *func_0208d638(u32 size, s32 align);
void func_0208d650(void *p);
void *func_0208cf4c(s32 a, s32 b);
W62Oam *func_0208cac0(s32 a, s32 b);
void *func_0208e360(s32 a, void (*cb)(void), s32 b, s32 c);
void func_0207f11c(void (*cb)(void));
void func_0207c708(s32 a, s32 b, s32 c);

#ifdef __cplusplus
}
#endif
#endif
