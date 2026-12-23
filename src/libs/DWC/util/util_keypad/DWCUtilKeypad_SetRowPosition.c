// flags: -O3,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr_0207e7a8;
typedef struct {
    void *f0[4];               /* 0x00 */
    OamAttr_0207e7a8 *a[10];   /* 0x10 */
    OamAttr_0207e7a8 *b[2];    /* 0x38 */
    void *c[2];                /* 0x40 */
    void *f48[4];              /* 0x48 */
} UnkStruct_0207e7a8;
typedef struct { u8 v[5]; } B5_0207e7a8;
typedef struct { u16 x; u16 y; } Pos_0207e7a8;

extern UnkStruct_0207e7a8 *sWork_util_keypad;
extern B5_0207e7a8 kRowKeyCounts_util_keypad;
extern B5_0207e7a8 kRowExtraKeyCounts_util_keypad;
extern B5_0207e7a8 kRowButtonCounts_util_keypad;
extern const Pos_0207e7a8 kKeyPositions_util_keypad[];
extern Pos_0207e7a8 kExtraKeyPositions_util_keypad[];
extern Pos_0207e7a8 kButtonPositions_util_keypad[];

void DWCUtilText_ArrangeObj(void *a, u32 x, int y, void *b, int c);
void DWCUtilObj_SetEffect(void *obj, int a, int b, int c);
void DWCUtilObj_SetPosition(void *obj, int a, u32 x, int y);

static inline void ClrEffect_0207e7a8(OamAttr_0207e7a8 *o) {
    o->attr01 &= ~0x3e000300;
}

static inline void SetPos_0207e7a8(OamAttr_0207e7a8 *o, int x, int y) {
    o->attr01 = (o->attr01 & ~0x01ff00ff) | (u8)y | ((x & 0x1ff) << 16);
}

void DWCUtilKeypad_SetRowPosition(int idx, int y) {
    B5_0207e7a8 na = kRowKeyCounts_util_keypad;
    B5_0207e7a8 nb = kRowExtraKeyCounts_util_keypad;
    B5_0207e7a8 nc = kRowButtonCounts_util_keypad;
    int k;
    int i;
    int b;
    i = 0;
    b = idx * 3;
    k = b;
    for (; i < na.v[idx]; i++, k++) {
        ClrEffect_0207e7a8(sWork_util_keypad->a[k]);
        SetPos_0207e7a8(sWork_util_keypad->a[k], kKeyPositions_util_keypad[k].x, y);
    }
    if (idx < 4) {
        DWCUtilText_ArrangeObj(sWork_util_keypad->f0[idx], kKeyPositions_util_keypad[b].x, y, sWork_util_keypad->f48[idx], 2);
    }
    for (i = 0; i < nb.v[idx]; i++) {
        ClrEffect_0207e7a8(sWork_util_keypad->b[i]);
        SetPos_0207e7a8(sWork_util_keypad->b[i], kExtraKeyPositions_util_keypad[i].x, y);
    }
    for (i = 0; i < nc.v[idx]; i++) {
        DWCUtilObj_SetEffect(sWork_util_keypad->c[i], -1, 0, 0);
        DWCUtilObj_SetPosition(sWork_util_keypad->c[i], -1, kButtonPositions_util_keypad[i].x, y);
    }
}

#pragma thumb reset
