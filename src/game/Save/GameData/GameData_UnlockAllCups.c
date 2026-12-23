// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w5/savecls.h>

#pragma thumb on
extern "C" void GameData_UnlockAllCups(u8 *p) {
    int i;
    for (i = 0; i <= 6; i++) {
        if (i < 6) p[0x174 + i] |= 1;
        SaveObj_Flush();
    }
}
#pragma thumb reset
