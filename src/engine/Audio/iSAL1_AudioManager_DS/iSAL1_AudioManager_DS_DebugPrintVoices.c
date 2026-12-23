// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "w17/obj57.h"

#pragma thumb on

extern "C" {
extern char data_02109ba4[];
extern char data_02109bd0[];
extern char data_02109bfc[];
extern char data_02109c28[];
extern char data_02109c30[];
extern char data_02109c34[];
extern char data_02109c38[];
extern char data_02109c3c[];
extern char data_02109c40[];
extern char data_02109c44[];
extern char data_02109c48[];
extern char data_02109c4c[];
extern char data_02109c50[];
extern char data_02109c54[];
extern char data_02109c58[];
extern char data_02109c5c[];
extern char data_02109c60[];

void Debug_Printf(const char *fmt, ...);
s32 iSAL1_Streamer_GetState(void *e);
s32 iSAL1_Channel_GetState(void *e);

s32 iSAL1_AudioManager_DS_DebugPrintVoices(UnkObj_w17 *o) {
    Debug_Printf(data_02109ba4);
    Debug_Printf(data_02109bd0);
    Debug_Printf(data_02109bfc);
    o->set[4].cur = -1;
    Debug_Printf(data_02109c28);
    while (PtrSet_w17_Next(&o->set[4], &o->set[4].cur)) {
        switch (iSAL1_Streamer_GetState(PtrSet_w17_Get(&o->set[4]))) {
        case 1:
            Debug_Printf(data_02109c30);
            break;
        case 10:
            Debug_Printf(data_02109c34);
            break;
        case 0:
            Debug_Printf(data_02109c38);
            break;
        case 8:
            Debug_Printf(data_02109c3c);
            break;
        case 7:
            Debug_Printf(data_02109c40);
            break;
        case 9:
            Debug_Printf(data_02109c44);
            break;
        case 4:
            Debug_Printf(data_02109c48);
            break;
        case 3:
            Debug_Printf(data_02109c4c);
            break;
        case 2:
            Debug_Printf(data_02109c50);
            break;
        case 6:
            Debug_Printf(data_02109c54);
            break;
        case 5:
            break;
        }
        Debug_Printf(data_02109c58);
    }
    Debug_Printf(data_02109c5c);
    Debug_Printf(data_02109c60);
    o->set[0].cur = -1;
    while (PtrSet_w17_Next(&o->set[0], &o->set[0].cur)) {
        switch (iSAL1_Channel_GetState(PtrSet_w17_Get(&o->set[0]))) {
        case 1:
            Debug_Printf(data_02109c30);
            break;
        case 0:
            Debug_Printf(data_02109c38);
            break;
        case 6:
            Debug_Printf(data_02109c3c);
            break;
        case 4:
            Debug_Printf(data_02109c48);
            break;
        case 2:
            Debug_Printf(data_02109c50);
            break;
        case 5:
            Debug_Printf(data_02109c54);
            break;
        case 3:
            break;
        }
        Debug_Printf(data_02109c58);
    }
    Debug_Printf(data_02109c5c);
    return 0;
}
}

#pragma thumb reset
