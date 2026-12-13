#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x38];
    void *f38;      /* 0x38 */
    u8 pad3c[4];
    u16 h40;        /* 0x40 */
    u8 pad42[0x11];
    u8 f53;         /* 0x53 */
} UnkObj_021202f8;

typedef struct {
    u8 f0;
    u8 f1;
    u16 f2;
    UnkObj_021202f8 *obj;
} UnkStruct_021202f8;

extern UnkStruct_021202f8 data_021202f8;
void func_020882d4(void);
void func_0207ca58(void);
s32 func_020cda84(s32 a, s32 b);
s32 func_020cda5c(s32 a, s32 b);
void func_02082620(void);
void func_020827b8(void);
void func_020882bc(s32 a);
void func_020882c4(void);
void func_02082958(void);
void func_0208e3c8(s32 a, void *task);

static inline void finish(void *task) {
    func_020882bc(func_020cda5c(data_021202f8.f2 * data_021202f8.obj->f53, data_021202f8.obj->h40));
    func_020882c4();
    func_02082958();
    data_021202f8.obj->f38 = NULL;
    func_0208e3c8(0, task);
}

void func_02082834(void *task) {
    s32 rem;
    s32 step;
    func_020882d4();
    func_0207ca58();
    if (data_021202f8.f2 > 4) {
        data_021202f8.f2 -= 4;
    } else {
        data_021202f8.f2 = 0;
    }
    step = 0x1c;
    rem = func_020cda84(data_021202f8.f2, step);
    if (rem == 0x18) {
        func_02082620();
        return;
    }
    if (rem > 0x18) {
        data_021202f8.f2 += (u16)(step - rem);
        rem = 0;
    }
    func_020827b8();
    if (rem == 0) {
        finish(task);
    }
}

#pragma thumb reset
