// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
extern "C" u8 *gRace;
extern "C" s32 Race_CountStillRacing(void *);
extern "C" s32 Race_HasAllRacerResults(void *);
extern "C" void ResultsPanel_Update(void *, s32);
#pragma thumb on
extern "C" void NetRaceMode_UpdateFinished(VCls *p) {
    s32 f = Race_CountStillRacing(gRace) != 0;
    if (Race_HasAllRacerResults(gRace) == 0) f = 1;
    if (!f) p->v20();
    ResultsPanel_Update(*(void **)(gRace + 0x58), f);
    p->v84();
}
#pragma thumb reset
