#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 attr01; u16 attr2; u16 attr3; } OamAttr;
typedef struct { OamAttr *oam; void *task; s8 x8; } UnkStruct_02120278;
typedef struct { u8 frame[4]; } UnkStruct_020fd4fc;

extern UnkStruct_02120278 *data_02120278;
extern UnkStruct_020fd4fc data_020fd4fc[];
int func_020de874(void);
int func_020de890(void);
void func_0208ca74(int a, int b, OamAttr *o);

#define REG_IME (*(vu16 *)0x04000208)

static inline u16 irq_disable(void) {
    u16 old = REG_IME;
    REG_IME = 0;
    return old;
}

static inline u16 irq_restore(u16 v) {
    u16 old = REG_IME;
    REG_IME = v;
    return old;
}

void func_0207cc10(void *task) {
    int frame = 0;
    u16 ime = irq_disable();
    if (func_020de874() != 0x8000) {
        frame = func_020de890();
    }
    irq_restore(ime);
    func_0208ca74(0, data_020fd4fc[data_02120278->x8].frame[frame], data_02120278->oam);
    data_02120278->oam->attr01 = (data_02120278->oam->attr01 & 0xfe00ff00) | 0x00e50026;
    data_02120278->oam->attr2 = (data_02120278->oam->attr2 & ~0xc00) | (2 << 10);
}

#pragma thumb reset
