#ifndef W47_G3B_H
#define W47_G3B_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 *cmd;
    u32 *param;
    u32 *bottom;
    u32 length;
    BOOL flag;
} W47_GXDLInfo;

void func_020ce66c(W47_GXDLInfo *p, u32 cmd, u32 param);
void func_020ce688(W47_GXDLInfo *p, s32 n);

#ifdef __cplusplus
}
#endif
#endif
