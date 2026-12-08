#ifndef W47_VRAMBANK_H
#define W47_VRAMBANK_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u16 lock;
    u16 bank[12];
} W47_VramBanks;

extern W47_VramBanks data_02129524;

void func_020cf68c(u32 mask);

#ifdef __cplusplus
}
#endif
#endif
