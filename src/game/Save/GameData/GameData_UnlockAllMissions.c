// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w5/savecls.h>

#pragma thumb on
extern "C" void GameData_UnlockAllMissions(u8 *p) {
    int i;
    for (i = 0; i < 0x37; i++) {
        if (i < 0x37) p[0x17a + i] |= 1;
        SaveObj_Flush();
    }
}
#pragma thumb reset
