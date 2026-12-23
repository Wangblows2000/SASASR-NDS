// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <w5/savecls.h>

/* Marks the 20 bits at save + 0x1b8, then refreshes the block at save + 0x174. */
#pragma thumb on
#pragma opt_loop_invariants off
extern "C" void GameData_UnlockAllRacers(u8 *p) {
    int i;
    for (i = 0; i <= 0x14; i++) {
        SetBit((u8 *)((u32)p + 0x1b8), i, 0x14);
        SaveData_CheckShopChallenges((void *)((u32)p + 0x174));
    }
}
#pragma opt_loop_invariants reset
#pragma thumb reset
