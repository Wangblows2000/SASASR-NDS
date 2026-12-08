#ifndef W34_GREQ_H
#define W34_GREQ_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W34GReq {
    s32 inUse;          /* 0x00 */
} W34GReq;

/* data_02121010: request table */
typedef struct W34GReqTab {
    s32 count;          /* 0x00 */
    s32 active;         /* 0x04 */
    s32 unk8;           /* 0x08 */
    W34GReq **reqs;     /* 0x0c */
} W34GReqTab;

extern W34GReqTab data_02121010;

void func_0209efe4(void);
void func_0209efe8(void);
void *func_0209c67c(u32 size);
void *func_0209c68c(void *p, u32 size);
void func_0209c69c(void *p);

#ifdef __cplusplus
}
#endif
#endif
