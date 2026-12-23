// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include <w43/rnd.h>

#pragma thumb on

static inline BOOL IsStackEmpty(void) {
    if ((s32)currentMtxCachePos_.idx <= 0) {
        return TRUE;
    } else {
        return FALSE;
    }
}

extern "C" void NNS_G2dPopMtx(void) {
    if (!IsStackEmpty()) {
        currentMtxCachePos_.idx--;
        if (*(u16 *)&firstSRTransformedMtxIdx_ > (s32)currentMtxCachePos_.idx) {
            *(u16 *)&firstSRTransformedMtxIdx_ = 0xfffe;
        }
    }
}

#pragma thumb reset
