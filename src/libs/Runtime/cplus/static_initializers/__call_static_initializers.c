#include <nitro/types.h>

typedef void (*CtorFunc)(void);
extern CtorFunc ARM9_CTOR_START[];

#pragma thumb on

void __call_static_initializers(void) {
    CtorFunc *p;
    for (p = ARM9_CTOR_START; p != NULL && *p != NULL; p++) {
        (*p)();
    }
}

#pragma thumb reset
