// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w7/vcls.h>
extern "C" u8 *gRace;
extern "C" void Race_CountStillRacing(void *);
#pragma thumb on
extern "C" void NetMode_UpdateFinished(VCls *p) {
    Race_CountStillRacing(gRace);
    p->v84();
    p->v80();
}
#pragma thumb reset
