#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 closed;
} UnkStruct_021203a8;

extern UnkStruct_021203a8 data_021203a8;
extern BOOL func_020daa50(s32 a);
extern void func_020d8488(void);
extern void func_020ce394(void);
extern void func_020ce360(void);

void func_0208db88(void) {
    if (data_021203a8.closed) {
        if (!((*(vu16 *)0x02ffffa8 & 0x8000) >> 15)) {
            if (func_020daa50(1)) {
                func_020d8488();
                func_020ce394();
                *(vu32 *)0x04001000 |= 1 << 16;
                func_020d8488();
                data_021203a8.closed = 0;
            }
        }
    } else {
        if ((*(vu16 *)0x02ffffa8 & 0x8000) >> 15) {
            func_020d8488();
            func_020ce360();
            *(vu32 *)0x04001000 &= 0xfffeffff;
            func_020d8488();
            if (func_020daa50(0)) {
                data_021203a8.closed = 1;
            }
        }
    }
}

#pragma thumb reset
