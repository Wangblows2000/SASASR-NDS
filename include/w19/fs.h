#ifndef W19_FS_H
#define W19_FS_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 pad0[0xc];
    u32 stat;
    u8 pad10[0x38];
} W19File;

void func_020cb280(W19File *f);                 /* init */
BOOL func_020cb61c(W19File *f, const char *p);  /* open */
u32 func_020cb628(W19File *f);                  /* length */
BOOL func_020cb3b8(W19File *f);                 /* close */
s32 func_020cb45c(W19File *f, void *dst, s32 n); /* read */

#ifdef __cplusplus
}
#endif
#endif
