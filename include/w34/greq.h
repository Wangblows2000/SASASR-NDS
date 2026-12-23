#ifndef W34_GREQ_H
#define W34_GREQ_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct W34GReq {
    s32 inUse;          /* 0x00 */
} W34GReq;

/* sGhiConnectionTable: request table */
typedef struct W34GReqTab {
    s32 count;          /* 0x00 */
    s32 active;         /* 0x04 */
    s32 unk8;           /* 0x08 */
    W34GReq **reqs;     /* 0x0c */
} W34GReqTab;

extern W34GReqTab sGhiConnectionTable;

void ghiLock(void);
void ghiUnlock(void);
void *gsimalloc(u32 size);
void *gsirealloc(void *p, u32 size);
void gsifree(void *p);

#ifdef __cplusplus
}
#endif
#endif
