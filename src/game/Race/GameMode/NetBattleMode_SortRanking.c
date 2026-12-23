#include <nitro/types.h>
#pragma thumb on
extern u8 *gRace;
extern u8 *gRacers[];
typedef struct { u8 pad[0x10]; s32 f10[5]; s32 f24[1]; } UnkStruct_020247d0;
void NetBattleMode_SortRanking(UnkStruct_020247d0 *p) {
    BOOL swapped;
    s32 i;
    do {
        swapped = FALSE;
        for (i = 0; i + 1 < *(s32 *)(gRace + 0x774); i++) {
            s32 a = p->f24[i];
            s32 b = p->f24[i + 1];
            s32 ta = *(s32 *)(gRacers[a] + 0xaa8);
            s32 tb = *(s32 *)(gRacers[b] + 0xaa8);
            if (p->f10[a] < p->f10[b] || (p->f10[a] < p->f10[b] && ta < tb)) {
                swapped = TRUE;
                p->f24[i] = b;
                p->f24[i + 1] = a;
            }
        }
    } while (swapped);
}
#pragma thumb reset
