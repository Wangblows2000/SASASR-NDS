#include <nitro/types.h>

#pragma thumb on

typedef struct UnkWm_020d1e10 {
    u8 pad0[0x14e4];
    u32 state[16];  /* 0x14e4 */
} UnkWm_020d1e10;

extern UnkWm_020d1e10 *data_02129600;

void func_020d5040(u32 val, void *dst, u32 len);
int func_020d1ab4(u32 type, u32 mask);
int func_020d1adc(void);
int func_020d1c54(void);

void func_020d1e10(void) {
    u16 m[5];
    u16 i;
    int r;

    func_020d5040(0, m, sizeof(m));
    for (i = 1; i <= 15; i++) {
        switch (data_02129600->state[i]) {
        case 2:
            m[0] |= (u16)(1 << i);
            break;
        case 5:
            m[1] |= (u16)(1 << i);
            break;
        case 4:
            m[2] |= (u16)(1 << i);
            break;
        case 8:
            m[3] |= (u16)(1 << i);
            break;
        case 11:
            m[4] |= (u16)(1 << i);
            break;
        }
    }
    if (m[3]) {
        r = func_020d1ab4(5, m[3]);
    } else if (m[0]) {
        r = func_020d1ab4(1, m[0]);
    } else if (m[4]) {
        r = func_020d1ab4(6, m[4]);
    } else if (m[2]) {
        r = func_020d1ab4(2, m[2]);
    } else if (m[1]) {
        r = func_020d1adc();
    } else {
        r = func_020d1c54();
    }
    if (r == 0x15) {
        func_020d1ab4(0, 0xffff);
    }
}

#pragma thumb reset
