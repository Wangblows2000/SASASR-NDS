#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8148];
    u32 f8148;
    void *f814c;
    u32 f8150;
} UnkStruct_0205f1c0;

extern char data_0210a644[];

void Debug_Printf(const char *fmt, ...);
void STAudio_Stop(void *p);

static inline void Stop_0205f1c0(UnkStruct_0205f1c0 *p) {
    switch (p->f8148) {
    case 0:
        break;
    case 1:
    case 2:
    case 3:
        STAudio_Stop(p->f814c);
        p->f8148 = 0;
        p->f8150 = 0;
        break;
    }
}

void AudioManager_StartRevengeMusic(UnkStruct_0205f1c0 *p, void *x) {
    Debug_Printf(data_0210a644);
    Stop_0205f1c0(p);
    p->f8148 = 1;
    p->f814c = x;
}

#pragma thumb reset
