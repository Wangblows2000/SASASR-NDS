#include <nitro/types.h>
#include "w49/thread.h"

typedef struct { u32 flag; W49ThreadQueue queue; } UnkStruct_020d8734;

u32 func_020d83fc(void);
u32 func_020d8410(u32 e);
void func_020d6d2c(W49ThreadQueue *queue);

#pragma thumb on

u32 func_020d8734(UnkStruct_020d8734 *ev, u32 pattern, s32 mode, u32 clearBits) {
    u32 result = 0;
    u32 enabled = func_020d83fc();
    switch (mode) {
    case 0:
        while ((ev->flag & pattern) != pattern) {
            func_020d6d2c(&ev->queue);
        }
        result = *(volatile u32 *)&ev->flag;
        break;
    case 1:
        while (!(ev->flag & pattern)) {
            func_020d6d2c(&ev->queue);
        }
        result = *(volatile u32 *)&ev->flag;
        break;
    }
    if (result) {
        ev->flag &= ~clearBits;
    }
    func_020d8410(enabled);
    return result;
}

#pragma thumb reset
