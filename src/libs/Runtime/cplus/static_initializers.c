#include <nitro/types.h>
#include "libs/Runtime/cplus/static_initializers.h"
#include "libs/Runtime/cplus/exception_frame.h"

#pragma thumb on

void __call_static_initializers(void) {
    CtorFunc *p;
    for (p = ARM9_CTOR_START; p != NULL && *p != NULL; p++) {
        (*p)();
    }
}

void __destroy_global_chain(void) {
    DestructorChain *p;
    while ((p = __global_destructor_chain) != NULL) {
        __global_destructor_chain = p->next;
        p->dtor(p->object, -1);
    }
}

#pragma thumb reset

