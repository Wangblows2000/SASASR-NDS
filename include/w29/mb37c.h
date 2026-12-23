#ifndef W29_MB37C_H
#define W29_MB37C_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u16 f6;
    u16 f8;
    u16 fa;
    u16 fc;
} UnkStruct_0212037c;

extern UnkStruct_0212037c *sWork_mov_mbp;

s32 MB_CommResponseRequest(u16 aid, s32 a);
u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);
void MB_DisconnectChild(u16 aid);

#ifdef __cplusplus
}
#endif
#endif
