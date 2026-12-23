#include <nitro/types.h>
#include "libs/GameSpy/gp/gpiUnique.h"
#include "libs/GameSpy/common/nonport.h"
#include "libs/GameSpy/gp/gpiCallback.h"
#include "libs/GameSpy/gp/gpiOperation.h"
#include "libs/GameSpy/gp/gpiUtility.h"
#include "libs/MSL/common/string.h"

#pragma thumb on

int gpiProcessRegisterUniqueNick(u8 **p, GPIOperation *r, const char *s) {
    GPICallback h;
    u32 *x;
    int ret;
    if (gpiCheckForError(p, s, 1)) {
        return 4;
    }
    if (strncmp(s, data_021114a0, 4) != 0) {
        gpiSetError((u8 *)p, 1, (s32)data_021114a8);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    h = r->callback;
    if (h.callback != 0) {
        x = ((void * (*)(u32))gsimalloc)(4);
        if (x == 0) {
            gpiSetErrorString((u8 *)p, (s32)data_021114d8);
            return 1;
        }
        *x = 0;
        ret = gpiAddCallback(p, h, x, (u8 *)r, 0);
        if (ret != 0) {
            return ret;
        }
    }
    gpiRemoveOperation(p, r);
    return 0;
}

int gpiProcessRegisterCdKey(u8 **p, GPIOperation *r, const char *s) {
    GPICallback h;
    u32 *x;
    int ret;
    if (gpiCheckForError(p, s, 1)) {
        return 4;
    }
    if (strncmp(s, data_021114e8, 4) != 0) {
        gpiSetError((u8 *)p, 1, (s32)data_021114a8);
        gpiCallErrorCallback(p, 3, 1);
        return 3;
    }
    h = r->callback;
    if (h.callback != 0) {
        x = ((void * (*)(u32))gsimalloc)(4);
        if (x == 0) {
            gpiSetErrorString((u8 *)p, (s32)data_021114d8);
            return 1;
        }
        *x = 0;
        ret = gpiAddCallback(p, h, x, (u8 *)r, 0);
        if (ret != 0) {
            return ret;
        }
    }
    gpiRemoveOperation(p, r);
    return 0;
}

#pragma thumb reset

