#include <nitro/types.h>

#pragma thumb on

BOOL SND_RecvCommandReply(u32 flags);
void NNSi_SndPlayerMain(void);
void NNSi_SndCaptureMain(void);
void NNSi_SndArcStrmMain(void);
void SND_FlushCommand(u32 flags);

void NNS_SndMain(void) {
    while (SND_RecvCommandReply(0) != 0) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}

#pragma thumb reset
