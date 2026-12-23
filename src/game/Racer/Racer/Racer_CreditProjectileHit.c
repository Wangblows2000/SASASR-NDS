#include <nitro/types.h>

typedef struct {
    u8 pad0[0x114];
    s32 f114;
} UnkStruct_0202d554_sub;

typedef struct {
    u8 pad0[0x764];
    UnkStruct_0202d554_sub *f764;
    u8 pad768[0x834 - 0x768];
    s32 f834;
    u8 pad838[0x83c - 0x838];
    u32 f83c;
    u8 pad840[0x9c8 - 0x840];
    s32 f9c8;
    s32 f9cc;
} UnkStruct_0202d554;

typedef struct {
    u8 pad0[0xc8];
    u8 fc8;
} UnkStruct_0202d554_arg;

extern u32 kRivals[];
extern u32 data_020ec3f8[];
typedef struct {
    u8 pad0[0xe4];
    u8 fe4[0xf0 - 0xe4];
    u8 ff0;
} UnkSub_0202d554;

typedef struct {
    u8 pad0[0x174];
    UnkSub_0202d554 sub;
} UnkG_0202d554;

extern UnkG_0202d554 *gGameData;
extern void *data_027e018c;
extern u8 *gRaceResults;

void Racer_PlayAttackVoice(UnkStruct_0202d554 *self, UnkStruct_0202d554 *other, UnkStruct_0202d554_arg *arg);
void SaveData_UnlockChallenge(UnkSub_0202d554 *p, s32 id);
BOOL NetManager_GetLinkType(void *p);
void SaveData_IncrementU8(UnkSub_0202d554 *p, u8 *q);
void SaveData_IncrementU32(UnkSub_0202d554 *p, u8 *q);

#pragma thumb on
static inline void Update_0202d554(UnkSub_0202d554 *s)
{
    SaveData_IncrementU8(s, &s->ff0);
    if (s->ff0 >= 0x28)
        SaveData_UnlockChallenge(s, 0x15);
}

static inline void Update2_0202d554(UnkSub_0202d554 *s)
{
    SaveData_IncrementU32(s, s->fe4);
}

void Racer_CreditProjectileHit(UnkStruct_0202d554 *self, UnkStruct_0202d554 *other, UnkStruct_0202d554_arg *arg)
{
    u32 i;
    u32 key;
    u32 v;
    Racer_PlayAttackVoice(self, other, arg);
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
        if (v == other->f83c)
            self->f9c8++;
        if (self->f764->f114 == 3) {
            if (++self->f9cc == 3)
                SaveData_UnlockChallenge(&gGameData->sub, 0x20);
        }
        if (NetManager_GetLinkType(data_027e018c) && gRaceResults[0x34c]) {
            Update_0202d554(&gGameData->sub);
        }
    }
    if (self->f834 == 0) {
        Update2_0202d554(&gGameData->sub);
        if (arg->fc8)
            SaveData_UnlockChallenge(&gGameData->sub, 0x22);
    }
}
#pragma thumb reset
