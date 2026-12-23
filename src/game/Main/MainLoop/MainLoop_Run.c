#include <nitro/types.h>
typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3[0xc - 3];
    u32 fc;
    u32 f10;
} UnkStruct_02114994;
extern UnkStruct_02114994 gMainLoop;
void MainLoop_LeaveState(u32);
void MainLoop_EnterState(void);
void MainLoop_RunFrame(void);

#pragma thumb on
void MainLoop_Run(void) {
    for (;;) {
        while (gMainLoop.b2 != 0) {
            gMainLoop.b2 = 0;
            MainLoop_LeaveState(gMainLoop.fc);
            gMainLoop.fc = gMainLoop.f10;
            MainLoop_EnterState();
        }
        MainLoop_RunFrame();
    }
}
#pragma thumb reset
