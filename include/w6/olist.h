#ifndef W6_OLIST_H
#define W6_OLIST_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* Object list used by GateList_Reset..func_02021xxx. */
typedef struct UnkObjList_02020ee8 {
    s32 count;
    s32 f4;
    void *items[100];
    u8 flags[100];
} UnkObjList_02020ee8;

#ifdef __cplusplus
}
#endif
#endif
