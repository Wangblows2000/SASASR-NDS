#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x8148];
    u32 f8148;
    void *f814c;
    u32 f8150;
} UnkStruct_0205f20c;

extern char data_0210a65c[];
extern char data_0210a66c[];

void Debug_Printf(const char *fmt, ...);
void STAudio_Stop(void *p);

static inline void Stop_0205f20c(UnkStruct_0205f20c *p) {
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

void AudioManager_StopRevengeMusic(UnkStruct_0205f20c *p) {
    Debug_Printf(data_0210a65c);
    if (p->f8148 == 2) {
        p->f8148 = 3;
        return;
    }
    Debug_Printf(data_0210a66c);
    Stop_0205f20c(p);
}

#pragma thumb reset
