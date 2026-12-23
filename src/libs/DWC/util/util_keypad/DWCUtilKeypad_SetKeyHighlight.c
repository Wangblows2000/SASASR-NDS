#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct {
    u8 pad0[0x10];
    OamAttr *a[10];     /* 0x10 */
    OamAttr *b[2];      /* 0x38 */
    void *c[1];         /* 0x40 */
} UnkStruct_02120280;
extern UnkStruct_02120280 *sWork_util_keypad;
extern u8 kKeyPalettes_util_keypad[];
extern u8 kButtonPalettes_util_keypad[];
void DWCUtilObj_SetModeAndPalette(void *obj, int a, int b, int pal);

static inline void setpal(OamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void DWCUtilKeypad_SetKeyHighlight(int idx, int pal) {
    int j;
    if (idx < 0) {
        return;
    }
    if (idx < 10) {
        setpal(sWork_util_keypad->a[idx], kKeyPalettes_util_keypad[pal]);
        return;
    }
    j = idx - 10;
    if (j < 2) {
        setpal(sWork_util_keypad->b[j], kKeyPalettes_util_keypad[pal]);
        return;
    }
    DWCUtilObj_SetModeAndPalette(sWork_util_keypad->c[idx - 12], -1, 0, kButtonPalettes_util_keypad[pal]);
}

#pragma thumb reset
