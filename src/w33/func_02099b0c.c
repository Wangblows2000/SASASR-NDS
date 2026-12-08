#include <nitro/types.h>
#include <w33/dwc33.h>

#pragma thumb on

W33Ent *func_02099978(void);
u64 func_020d7dd8(void);
s32 func_02099778(void);
W33Ent *func_020999a4(s32 idx);
BOOL func_02091a04(u8 aid);

u64 func_02099b0c(void) {
    W33Ent *self;
    s32 n;
    s32 pos;
    u64 t;
    s32 i;
    W33Ent *e;

    self = func_02099978();
    t = func_020d7dd8();
    t += 0x17f898;
    n = 0;
    pos = 0;
    if (func_02099778() > 2) {
        for (i = 1; i < func_02099778(); i++) {
            e = func_020999a4(i);
            if (self == e) {
                pos = i;
            } else {
                func_02091a04(e->unk16);
                if (func_02091a04(e->unk16)) {
                    n++;
                }
            }
        }
    }
    t += (s64)n * 0x17f898ULL;
    t += ((s64)((func_02099778() - 1 - pos) * 6000) * 0x82eaULL) >> 6;
    return t;
}

#pragma thumb reset
