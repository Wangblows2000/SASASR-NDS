#include <nitro/types.h>

#pragma thumb on

void func_0208897c(void);
s32 func_02084e40(void);
BOOL func_02084af8(void);
void func_02089254(s32 a);
void func_02085228(s32 a);
void func_02085428(void);
void func_02084380(s32 a);

BOOL func_02084324(void) {
    s32 r;
    func_0208897c();
    r = func_02084e40();
    if (r == 0xe) {
        return FALSE;
    }
    if (!func_02084af8()) {
        func_02089254(9);
        return TRUE;
    }
    func_02085228(r);
    switch (r) {
    case 0:
    case 1:
    case 4:
    case 5:
    case 6:
        break;
    case 2:
    case 3:
    case 7:
    case 8:
        func_02085428();
        break;
    }
    func_02084380(r);
    return TRUE;
}

#pragma thumb reset
