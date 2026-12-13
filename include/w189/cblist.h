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

u32 func_020d83fc(void);
void func_020d8410(u32 e);

#ifdef __cplusplus
}
#endif
#endif
