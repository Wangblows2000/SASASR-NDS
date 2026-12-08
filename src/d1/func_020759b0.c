// bss: 0x0211dd58-0x0211dd60
#include <nitro/types.h>

#pragma thumb on

char data_0211dd58[8] = {0};

void func_020d5208(const void *src, void *dst, u32 n);

char *func_020759b0(void) {
    char *p = data_0211dd58;
    func_020d5208((void *)0x02fffe0c, p, 4);
    data_0211dd58[4] = 0;
    return p;
}

#pragma thumb reset
