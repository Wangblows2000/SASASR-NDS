#include <nitro/types.h>
#include "w30/work.h"

#pragma thumb on

extern void func_0208ba1c(void);
extern BOOL func_0208b58c(void);

BOOL func_0208ba78(void) {
    switch (data_02120388->fa90) {
    case 1:
    case 0x1a:
    case 0x1d:
        func_0208ba1c();
        func_0208b58c();
        data_02120388->fa90 = 2;
        return TRUE;
    }
    return FALSE;
}

#pragma thumb reset
