#ifndef LIBS_RUNTIME_CPLUS_STATIC_INITIALIZERS_H
#define LIBS_RUNTIME_CPLUS_STATIC_INITIALIZERS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/Runtime/cplus/exception_frame.h"

typedef struct DestructorChain DestructorChain;

struct DestructorChain {
    /* 000 */ struct DestructorChain *next;
    /* 004 */ ExcDtor dtor;
    /* 008 */ void *object;
};

typedef void (*CtorFunc)(void);

#ifdef __cplusplus
extern "C" {
#endif

extern CtorFunc ARM9_CTOR_START[];
extern DestructorChain *__global_destructor_chain;

void __call_static_initializers(void);
void __destroy_global_chain(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_RUNTIME_CPLUS_STATIC_INITIALIZERS_H */
