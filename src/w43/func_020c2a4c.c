// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

static inline BOOL IsStackEmpty(void) {
    if ((s32)data_0212513c.idx <= 0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

extern "C" void func_020c2a4c(void) {
    if (!IsStackEmpty()) {
        data_0212513c.idx--;
        if (*(u16 *)&data_02113a38 > (s32)data_0212513c.idx) {
            *(u16 *)&data_02113a38 = 0xfffe;
        }
    }
}

#pragma thumb reset
