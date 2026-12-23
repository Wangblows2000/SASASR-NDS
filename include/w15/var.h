#ifndef W15_VAR_H
#define W15_VAR_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */
typedef struct UnkVar_w15 {
    s32 a;
    s32 b;
} UnkVar_w15;

void ScriptVariant_Assign(void *dst, UnkVar_w15 *src);
void ScriptVariant_dtor(UnkVar_w15 *v);

#ifdef __cplusplus
}
#endif
#endif
