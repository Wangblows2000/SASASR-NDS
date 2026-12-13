#include <nitro/types.h>

typedef struct {
    u8 _0[8];
    u32 initialized;  /* 0x08 */
    u32 done;         /* 0x0c */
    u8 _10[8];
    BOOL (*cb)(void); /* 0x18 */
} UnkState_020e0340;

extern UnkState_020e0340 data_0212c288;

void func_020e0384(void);
void func_020d86f4(void);

#pragma thumb on
void func_020e0340(u32 tag, u32 data, BOOL err) {
    if ((data & 0x3f) == 0x11) {
        if (data_0212c288.done == 0) {
            BOOL r = FALSE;
            if (data_0212c288.cb != NULL) {
                r = data_0212c288.cb();
            }
            if (r) {
                func_020e0384();
            }
            data_0212c288.done = 1;
        }
    } else {
        func_020d86f4();
    }
}
#pragma thumb reset
