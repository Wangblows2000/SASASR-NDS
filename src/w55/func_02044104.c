#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

s32 func_020434ac(UnkStruct_wlobj *p);
s32 func_020917f4(void);
void func_020916c4(void);
void func_02090fb0(void);
void func_0208f034(void);

void func_02044104(UnkStruct_wlobj *p) {
    BOOL ret = FALSE;
    switch (p->f31c0) {
    case 3:
        p->f31b3 = ret;
        p->f31b4 = ret;
        if (func_020917f4() > 1) {
            func_020916c4();
        }
        func_02090fb0();
        p->f10 = 3;
        if (p->f31b8 != 9) {
            p->f31b8 = 0;
            p->f31bc = 0;
        }
        p->f31c0 = 0;
        ret = TRUE;
        p->f31b6 = ret;
        break;
    case 4:
        if (p->f31b5) {
            func_0208f034();
        }
        p->f31b5 = 0;
        if (p->f31b8 != 9) {
            p->f31b8 = 0;
            p->f31bc = 0;
        }
        break;
    case 5:
        ret = TRUE;
        break;
    case 6:
        if (p->f31b4) {
            p->f31b3 = ret;
            p->f31b4 = ret;
            if (func_020917f4() > 1) {
                func_020916c4();
                p->f31b0 = ret;
            }
            func_02090fb0();
        }
        if (func_020434ac(p) == 6) {
            p->f10 = 4;
        }
        if (p->f31b5) {
            func_0208f034();
        }
        p->f31b5 = 0;
        ret = TRUE;
        break;
    case 2:
        if (p->f31b8 != 9) {
            p->f31b8 = ret;
            p->f31bc = ret;
        }
        break;
    case 0:
    case 1:
    case 7:
        break;
    }
    p->f31c0 = 0;
    if (ret) {
        p->f31b6 = 1;
    }
}

#pragma thumb reset
