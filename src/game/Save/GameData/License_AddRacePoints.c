#include <nitro/types.h>
typedef struct { u8 pad[0x1c]; u8 rank; u8 pad2[3]; } UnkStruct_020158a8_e;
extern u8 *gGameData;
extern u32 kLicenseRankMiles[];
typedef struct { u8 pad[0x14]; u32 score; } UnkStruct_020158a8;

#define CUR(g) ((UnkStruct_020158a8_e *)((g) + (g)[0x1484] * 0x18))

#pragma thumb on
void License_AddRacePoints(UnkStruct_020158a8 *p, u32 add) {
    p->score += add;
    if (p->score >= 99999999) p->score = 99999999;
    if (p->score >= kLicenseRankMiles[1]) CUR(gGameData)->rank = 1;
    if (p->score >= kLicenseRankMiles[2]) CUR(gGameData)->rank = 2;
    if (p->score >= kLicenseRankMiles[3]) CUR(gGameData)->rank = 3;
    if (p->score >= kLicenseRankMiles[4]) CUR(gGameData)->rank = 4;
    if (p->score >= kLicenseRankMiles[5]) CUR(gGameData)->rank = 5;
    if (p->score >= kLicenseRankMiles[6]) CUR(gGameData)->rank = 6;
}
#pragma thumb reset
