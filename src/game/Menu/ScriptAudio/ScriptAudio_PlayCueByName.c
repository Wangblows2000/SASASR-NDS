#include <nitro/types.h>
#pragma thumb on
typedef struct { const char *f0; } UnkArgs_0204bb30;
typedef struct { u8 pad[0xc]; UnkArgs_0204bb30 *fc; } UnkMsg_0204bb30;
extern u8 *gGameData;
extern char data_0210844c[];
u32 Audio_HashString(const char *);
void STAudio_SetVolume(u32, u32);
void STAudio_Play(u32, s32, s32);
void ScriptAudio_PlayCueByName(void *o, UnkMsg_0204bb30 *m) {
    u32 h;
    u32 r;
    u8 v;
    h = Audio_HashString(m->fc->f0);
    r = Audio_HashString(data_0210844c);
    if (h == r) {
        v = gGameData[0x11e];
        STAudio_SetVolume(r, v == 0 ? 10000 : (u16)((10 - v) * 300));
    }
    STAudio_Play(h, 0, 0);
}
#pragma thumb reset
