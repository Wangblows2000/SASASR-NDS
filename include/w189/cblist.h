#ifndef W189_CBLIST_H
#define W189_CBLIST_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct CbNode_w189 {
    void (*fn)(void *arg);
    void *arg;
    s32 key;
    struct CbNode_w189 *next;
} CbNode_w189;

u32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(u32 e);

#ifdef __cplusplus
}
#endif
#endif
