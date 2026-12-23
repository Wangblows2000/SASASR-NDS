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

void FS_InitFile(W19File *f);                 /* init */
BOOL FS_OpenFile(W19File *f, const char *p);  /* open */
u32 FS_GetLength(W19File *f);                  /* length */
BOOL FS_CloseFile(W19File *f);                 /* close */
s32 FS_ReadFile(W19File *f, void *dst, s32 n); /* read */

#ifdef __cplusplus
}
#endif
#endif
