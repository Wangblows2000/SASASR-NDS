// cc: dsi/1.1 (does NOT match default 2.0/sp2p3)
#include <nitro/types.h>

#pragma thumb on

typedef struct { u32 p[6]; } UnkTbl_0200e054;
extern UnkTbl_0200e054 gRacers;

typedef struct {
    u32 src;
    u32 f4;
    u32 f8;
    u8 fc;
    u8 pad[3];
} UnkEntry_0200e054;

typedef struct {
    u8 pad0[0x14];
    UnkEntry_0200e054 entries[6];
    UnkEntry_0200e054 *sorted[6];
    u8 flags[6];
} UnkStruct_0200e054;

void ShellSort(void *base, s32 n, s32 size, void *cmp);
s32 ResultsPanel_CompareRaceTime(const void *, const void *);

void ResultsPanel_SortRacers(UnkStruct_0200e054 *p, s32 n) {
    s32 i;
    for (i = 0; i < n; i++) {
        p->entries[i].src = gRacers.p[i];
        p->entries[i].fc = *(u8 *)(gRacers.p[i] + 0xacc);
        p->entries[i].f8 = *(u32 *)(gRacers.p[i] + 0xaa8);
        p->entries[i].f4 = *(u32 *)(gRacers.p[i] + 0x83c);
    }
    ShellSort(p->sorted, n, 4, ResultsPanel_CompareRaceTime);
    for (i = 0; i < 6; i++) {
        if (p->sorted[i]->fc) {
            p->flags[i] = 1;
        } else {
            p->flags[i] = 0;
        }
    }
}

#pragma thumb reset
