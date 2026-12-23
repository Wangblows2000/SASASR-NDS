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

void G3CS_Direct1(W47_GXDLInfo *p, u32 cmd, u32 param);
void G3C_UpdateGXDLInfo(W47_GXDLInfo *p, s32 n);

#ifdef __cplusplus
}
#endif
#endif
