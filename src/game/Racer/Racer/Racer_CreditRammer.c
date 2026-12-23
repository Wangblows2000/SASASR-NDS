#include <nitro/types.h>

typedef struct {
    u8 pad0[0x114];
    s32 f114;
} UnkSub764_0202677c;

typedef struct {
    u8 pad0[0x764];
    UnkSub764_0202677c *f764;
    u8 pad768[0x834 - 0x768];
    s32 f834;
    u8 pad838[0x83c - 0x838];
    u32 f83c;
    u8 pad840[0x9c8 - 0x840];
    s32 f9c8;
    s32 f9cc;
} UnkRacer_0202677c;

typedef struct {
    u8 pad0[0x83c];
    u32 f83c;
    u8 pad840[0x9c0 - 0x840];
    UnkRacer_0202677c *f9c0;
    s32 f9c4;
    u8 pad9c8[0xaa8 - 0x9c8];
    s32 faa8;
} UnkStruct_0202677c;

typedef struct {
    u8 pad0[0xf0];
    u8 ff0;
} UnkSub_0202677c;

typedef struct {
    u8 pad0[0x174];
    UnkSub_0202677c sub;
} UnkG_0202677c;

extern u32 kRivals[];
extern u32 data_020ec3f8[];
extern UnkG_0202677c *gGameData;
extern void *data_027e018c;
extern u8 *gRaceResults;

void Racer_PlayAttackVoice(UnkRacer_0202677c *self, UnkStruct_0202677c *other);
void SaveData_UnlockChallenge(UnkSub_0202677c *p, s32 id);
BOOL NetManager_GetLinkType(void *p);
void SaveData_IncrementU8(UnkSub_0202677c *p, u8 *q);

#pragma thumb on
static inline void Update_0202677c(UnkSub_0202677c *s)
{
    SaveData_IncrementU8(s, &s->ff0);
    if (s->ff0 >= 0x28)
        SaveData_UnlockChallenge(s, 0x15);
}

void Racer_CreditRammer(UnkStruct_0202677c *o, s32 flag)
{
    UnkRacer_0202677c *self = o->f9c0;
    u32 key;
    u32 i;
    u32 v;

    if (self == 0 || flag != 0) {
        return;
    }
    if (o->faa8 - o->f9c4 < 210) {
        if (self->f834 == 0) {
            SaveData_UnlockChallenge(&gGameData->sub, 0x23);
        }
        Racer_PlayAttackVoice(self, o);
        if (self->f834 == 0) {
            key = self->f83c;
            for (i = 0; i < 20; i++) {
                if (key == kRivals[i * 2]) {
                    v = data_020ec3f8[i * 2];
                    goto found;
                }
            }
            v = 0;
found:
            if (v == o->f83c)
                self->f9c8++;
            if (self->f764->f114 == 3) {
                if (++self->f9cc == 3)
                    SaveData_UnlockChallenge(&gGameData->sub, 0x20);
            }
            if (NetManager_GetLinkType(data_027e018c) && gRaceResults[0x34c]) {
                Update_0202677c(&gGameData->sub);
            }
        }
    }
    o->f9c0 = 0;
}
#pragma thumb reset
