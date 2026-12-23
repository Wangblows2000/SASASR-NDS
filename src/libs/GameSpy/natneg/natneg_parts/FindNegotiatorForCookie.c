#include <nitro/types.h>
#include "libs/GameSpy/natneg/natneg.h"
#include "libs/GameSpy/common/darray.h"

#pragma thumb on

_NATNegotiator *FindNegotiatorForCookie(s32 key) {
    s32 i;
    _NATNegotiator *e;
    if ((*(s32 *)&sStatics_natneg) == 0) return NULL;
    for (i = 0; i < ArrayLength((u8 *)(*(s32 *)&sStatics_natneg)); i++) {
        e = ArrayNth((DArrayImplementation *)(*(s32 *)&sStatics_natneg), i);
        if (e->cookie == key) return e;
    }
    return NULL;
}

#pragma thumb reset
