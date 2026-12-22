#include <nitro/types.h>
#include <w188/tp.h>

u32 func_020d83fc(void);
void func_020d8410(u32 e);
s32 func_020d88dc(u32 tag, u32 data, BOOL flag);

#pragma thumb on
static inline BOOL Start_020d9e90(u16 vcount, u8 freq) {
    if (func_020d88dc(6, 0x02000100 | freq, 0) < 0) {
        return FALSE;
    }
    if (func_020d88dc(6, 0x01010000 | vcount, 0) < 0) {
        return FALSE;
    }
    return TRUE;
}

void func_020d9e90(u16 vcount, u16 freq, W188TpSample *buf, u16 n) {
    u8 ok;
    u32 e;
    u32 i;

    data_0212b6a4.buf = buf;
    data_0212b6a4.idx = 0;
    data_0212b6a4.freq = freq;
    data_0212b6a4.n = n;
    for (i = 0; i < n; i++) {
        data_0212b6a4.buf[i].touch = 0;
    }
    e = func_020d83fc();
    ok = Start_020d9e90(vcount, (u8)freq);
    if (!ok) {
        func_020d8410(e);
        data_0212b6a4.err |= 2;
        if (data_0212b6a4.cb != NULL) {
            data_0212b6a4.cb(1, 4, 0);
        }
        return;
    }
    data_0212b6a4.busy |= 2;
    data_0212b6a4.err &= (u16)~2;
    func_020d8410(e);
}
#pragma thumb reset
