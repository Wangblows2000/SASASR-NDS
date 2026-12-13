#include <nitro/types.h>

typedef struct {
    u8 pad0[0x20];
    u8 vol;
} UnkData_020c6884;

typedef struct {
    u8 pad0[4];
    UnkData_020c6884 *data;
    u8 pad8[0x14];
    u8 fader[0x10];
    u8 state;
    u8 started;
    u8 pad2e;
    u8 pending;
    u32 handle;
    u8 pad34[8];
    u8 ch;
    u8 pad3d;
    s16 curVol;
    u8 vol0;
    u8 vol1;
} UnkPlayer_020c6884;

extern u8 data_021263bc[];
extern const s16 data_021028a8[];

u32 func_020d97f8(void);
UnkPlayer_020c6884 *func_020c02f0(void *list, UnkPlayer_020c6884 *p);
BOOL func_020d9610(u32 handle);
void func_020c6bf4(UnkPlayer_020c6884 *p);
void func_020c9428(void *fader);
s32 func_020c9408(void *fader);
void func_020d9074(u32 ch, s32 vol);
BOOL func_020c9438(void *fader);
void func_020c6b74(UnkPlayer_020c6884 *p);
void func_020d9050(u32 ch);

#pragma thumb on
void func_020c6884(void)
{
    UnkPlayer_020c6884 *next;
    u32 status;
    s32 a;
    UnkPlayer_020c6884 *p;
    s32 b;
    s32 vol;

    status = func_020d97f8();
    p = func_020c02f0(data_021263bc, NULL);

    while (p != NULL) {
        next = func_020c02f0(data_021263bc, p);
        if (!p->started) {
            if (func_020d9610(p->handle)) {
                p->started = 1;
            }
        }
        if (p->started && !(status & (1 << p->ch))) {
            func_020c6bf4(p);
        } else {
            func_020c9428(p->fader);
            a = data_021028a8[p->vol1];
            b = data_021028a8[p->vol0];
            vol = data_021028a8[p->data->vol];
            {
                s32 d = data_021028a8[func_020c9408(p->fader) >> 8];
                vol = d + (vol + (b + a));
            }
            if (vol < -0x8000) {
                vol = -0x8000;
            } else if (vol > 0x7fff) {
                vol = 0x7fff;
            }
            if (vol != p->curVol) {
                func_020d9074(p->ch, vol);
                p->curVol = vol;
            }
            if (p->state == 2 && func_020c9438(p->fader)) {
                func_020c6b74(p);
            }
            if (p->pending) {
                func_020d9050(p->ch);
                p->pending = 0;
            }
        }
        p = next;
    }
}
#pragma thumb reset
