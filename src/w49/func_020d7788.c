#include <nitro/types.h>

typedef struct { BOOL initialized; BOOL mainExInitialized; } UnkStruct_0212997c;
extern UnkStruct_0212997c data_0212997c;
u32 func_020d70c4(void);

#pragma thumb on

void *func_020d7788(u32 id) {
    switch (id) {
    case 0:
        return (void *)0x0212ce60;
    case 2:
        if (!data_0212997c.mainExInitialized) {
            return 0;
        }
        if ((func_020d70c4() & 0xf) == 1) {
            return 0;
        }
        return (void *)0x023e0000;
    case 3:
        return (void *)0x01ffffa0;
    case 4:
        return (void *)0x027e01a0;
    case 5:
        return (void *)0x02fff000;
    case 6:
        return (void *)0x037f8000;
    default:
        return 0;
    }
}

#pragma thumb reset
