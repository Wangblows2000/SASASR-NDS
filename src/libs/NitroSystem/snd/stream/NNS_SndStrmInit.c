#include <nitro/types.h>
#include <w44/sndstrm.h>

#pragma thumb on

extern u32 sInitialized_stream;
extern u8 sStrmList[];

void NNS_FndInitList(void *list, u32 ofs);
void BeginSleep_stream(void *arg);
void EndSleep_stream(void *arg);

void NNS_SndStrmInit(W44Strm *s) {
    if (sInitialized_stream == 0) {
        NNS_FndInitList(sStrmList, 0);
        sInitialized_stream = 1;
    }
    s->func0 = BeginSleep_stream;
    s->arg0 = s;
    s->func1 = EndSleep_stream;
    s->chMask = 0;
    s->numCh = 0;
    s->arg1 = s;
    s->flags.active = 0;
    s->flags.started = 0;
}

#pragma thumb reset
