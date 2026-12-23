#ifndef W62_WM380_H
#define W62_WM380_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    u8 pad0[0xc];
    u16 fc;
    u16 fe;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    u8 pad1a[0x32 - 0x1a];
    u16 f32;
    u16 f34;
    u16 f36;
    u8 pad38[0x40 - 0x38];
    s32 f40;
    s32 f44;
    u8 pad48[0x4c - 0x48];
    BOOL (*f4c)(void *msg);
    u8 pad50[0x52 - 0x50];
    u16 f52;
    u8 pad54[0x12a0 - 0x54];
    u32 f12a0;
    u32 f12a4;
} W62Wm380Work;

typedef struct {
    void (*log)(u32 mask, const void *fmt, ...);
    W62Wm380Work *f4;
} W62Wm380;

extern W62Wm380 sState_mov_wh;

void DWCi_MOV_WH_SetError(s32 err);
void DWCi_MOV_WH_ChangeSysState(s32 st);

#ifdef __cplusplus
}
#endif
#endif
