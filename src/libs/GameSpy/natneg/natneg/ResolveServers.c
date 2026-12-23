#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    u32 f4;
    u32 pad8[3];
    u32 f14;
    u32 f18;
    u32 pad1c;
    u32 f20;
    u32 f24;
    u32 f28;
} UnkStruct_0212170c;

extern UnkStruct_0212170c sStatics_natneg;
extern u8 data_0211193c[];
extern u8 data_02111958[];
extern u8 data_02111974[];
u32 ResolveServer(u32 a, void *b);

BOOL ResolveServers(void) {
    if (sStatics_natneg.f28 == 0) {
        sStatics_natneg.f28 = ResolveServer(sStatics_natneg.f4, data_0211193c);
    }
    if (sStatics_natneg.f24 == 0) {
        sStatics_natneg.f24 = ResolveServer(sStatics_natneg.f18, data_02111958);
    }
    if (sStatics_natneg.f20 == 0) {
        sStatics_natneg.f20 = ResolveServer(sStatics_natneg.f14, data_02111974);
    }
    if (sStatics_natneg.f28 == 0 || sStatics_natneg.f24 == 0 || sStatics_natneg.f20 == 0) {
        return FALSE;
    }
    return TRUE;
}

#pragma thumb reset
