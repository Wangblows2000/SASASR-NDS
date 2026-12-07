#ifndef W15_VAR_H
#define W15_VAR_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* 8-byte tagged value {data, type}; func_0206c784 is its destructor,
   func_0206c61c(dst, src) assigns it into a menu item slot */
typedef struct UnkVar_w15 {
    s32 a;
    s32 b;
} UnkVar_w15;

void func_0206c61c(void *dst, UnkVar_w15 *src);
void func_0206c784(UnkVar_w15 *v);

#ifdef __cplusplus
}
#endif
#endif
