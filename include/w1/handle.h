#ifndef W1_HANDLE_H
#define W1_HANDLE_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* 4-byte handle passed by value (CW spills it and loads through its address). */
typedef struct UnkStruct_Handle4 {
    u32 v;
} UnkStruct_Handle4;

#ifdef __cplusplus
}
#endif
#endif
