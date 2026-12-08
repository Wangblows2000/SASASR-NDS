#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

extern u8 data_02129580[];
u32 func_020d4484(void);
u32 func_020d4490(void);
void func_020dfcc0(u32 a, void *buf, u32 size, u32 b, u32 c, u32 d);
void func_020d2be4(void);

BOOL func_020d2c54(void) {
    u8 *cur;
    if (data_0212954c.list == NULL) {
        func_020dfcc0(0, data_02129580, 0x70, func_020d4484(), func_020d4490(), 8);
        return FALSE;
    }
    cur = data_0212954c.cur;
    if (cur == NULL || (cur = *(u8 **)(cur + 0x4bc)) == NULL) {
        cur = *(u8 *volatile *)&data_0212954c.list;
    }
    data_0212954c.cur = cur;
    func_020d2be4();
    data_0212956c.f6 = data_0212954c.cur[0x4b4];
    data_0212956c.state = 2;
    return TRUE;
}

#pragma thumb reset
