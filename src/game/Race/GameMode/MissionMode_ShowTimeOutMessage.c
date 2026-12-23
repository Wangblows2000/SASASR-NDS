#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_027e006c {
    u8 pad[0x5c];
    void *f5c;
} UnkStruct_027e006c;

extern UnkStruct_027e006c *gRace;
BOOL Race_GetTimer(UnkStruct_027e006c *p);
void MissionEndMessages_ShowTimeUp(void *p);

void MissionMode_ShowTimeOutMessage(u8 *p0) {
    if (*(u8 *)(*(u8 **)(p0 + 0x8) + 0xacc) != 0) {
        if (Race_GetTimer(gRace) == 0) {
            MissionEndMessages_ShowTimeUp(gRace->f5c);
        }
    }
}

#pragma thumb reset
