// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
extern "C" u8 *gRace;
extern "C" void MissionEndMessages_Update(void *, s32);
#pragma thumb on
extern "C" void MissionHitContestMode_UpdateFinished(VCls *p) {
    MissionEndMessages_Update(*(void **)(gRace + 0x5c), 0);
    p->v80();
}
#pragma thumb reset
