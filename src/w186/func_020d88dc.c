#include <nitro/types.h>

typedef struct {
    u32 tag : 5;
    u32 err : 1;
    u32 data : 26;
} UnkPxiMsg;

u32 func_020d83fc(void);
u32 func_020d8410(u32 e);

#pragma thumb on
s32 func_020d88dc(u32 tag, u32 data, BOOL err) {
    UnkPxiMsg m;
    u32 e;
    m.tag = tag;
    m.err = err;
    m.data = data;
    if (*(vu16 *)0x04000184 & 0x4000) {
        *(vu16 *)0x04000184 |= 0xc000;
        return -1;
    }
    e = func_020d83fc();
    if (*(vu16 *)0x04000184 & 2) {
        func_020d8410(e);
        return -2;
    }
    *(vu32 *)0x04000188 = *(u32 *)&m;
    func_020d8410(e);
    return 0;
}
#pragma thumb reset
