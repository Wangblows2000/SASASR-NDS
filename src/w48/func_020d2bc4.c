#include <nitro/types.h>
#include <w48/mb.h>

#pragma thumb on

void func_020d2be4(void);

void func_020d2bc4(void) {
    data_0212954c.list = NULL;
    data_0212954c.cur = NULL;
    data_0212956c.state = 1;
    data_0212954c.f14 = 0;
    func_020d2be4();
}

#pragma thumb reset
