// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c99
#include <nitro/types.h>
typedef struct { u32 v; } UnkHash;
typedef struct VCls38 { void (**vt)(); } VCls38;
typedef struct UnkClass_02022b34 {
    u8 pad[0xc];
    s32 fc;
    u32 f10;
    VCls38 *f14[1];
} UnkClass_02022b34;
extern u32 sMissionEndMarkerTypeHashGuard;
extern UnkHash sMissionEndMarkerTypeHash;
extern char data_021046f8[];
extern void *data_027e0060;
extern u8 *gGameData;
u32 NameHash_FromString(UnkHash *, const char *);
u8 *EntityManager_FindFirstByType(void *, u32);
void MissionAirTargetMode_AdvanceTargets(void *, s32);
#pragma thumb on
static inline UnkHash getHash(void) {
    if (!(sMissionEndMarkerTypeHashGuard & 1)) {
        sMissionEndMarkerTypeHash.v = NameHash_FromString(&sMissionEndMarkerTypeHash, data_021046f8);
        sMissionEndMarkerTypeHashGuard |= 1;
    }
    return sMissionEndMarkerTypeHash;
}
void MissionAirTargetMode_Start(UnkClass_02022b34 *p) {
    u8 *r;
    s32 i;
    r = EntityManager_FindFirstByType(data_027e0060, getHash().v);
    if (r != NULL) {
        *(u32 *)(gGameData + 0xbe4) = *(u32 *)(r + 0x68);
    }
    for (i = 0; i < p->fc; i++) {
        p->f14[i]->vt[14](p->f14[i], 0);
    }
    MissionAirTargetMode_AdvanceTargets(p, 1);
}
#pragma thumb reset
