#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct {
    u8 pad0[0x30];
    OamAttr *a[0x2f];   /* 0x30 */
    OamAttr *b[4];      /* 0xec */
    void *c[1];         /* 0xfc */
} UnkStruct_0212027c;
extern UnkStruct_0212027c *sWork_util_keyboard;
extern u8 kKeyPalettes_util_keyboard[];
extern u8 kButtonPalettes_util_keyboard[];
void DWCUtilObj_SetModeAndPalette(void *obj, int a, int b, int pal);

static inline void setpal(OamAttr *o, int pal) {
    o->attr01 &= ~0xc00;
    o->attr2 = (o->attr2 & ~0xf000) | (pal << 12);
}

void DWCUtilKeyboard_SetKeyHighlight(int idx, int pal) {
    int j;
    if (idx < 0) {
        return;
    }
    if (idx < 0x2f) {
        setpal(sWork_util_keyboard->a[idx], kKeyPalettes_util_keyboard[pal]);
        return;
    }
    j = idx - 0x2f;
    if (j < 4) {
        setpal(sWork_util_keyboard->b[j], kKeyPalettes_util_keyboard[pal]);
        return;
    }
    DWCUtilObj_SetModeAndPalette(sWork_util_keyboard->c[idx - 0x33], -1, 0, kButtonPalettes_util_keyboard[pal]);
}

#pragma thumb reset
