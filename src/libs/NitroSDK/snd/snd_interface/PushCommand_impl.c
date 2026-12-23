#include <nitro/types.h>

typedef struct {
    u32 next;
    u32 id;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} W187SndCmd;

W187SndCmd *SND_AllocCommand(u32 flags);
void SND_PushCommand(W187SndCmd *cmd);

#pragma thumb on
void PushCommand_impl(u32 id, u32 a, u32 b, u32 c, u32 d) {
    W187SndCmd *cmd = SND_AllocCommand(1);
    if (cmd != NULL) {
        cmd->id = id;
        cmd->a = a;
        cmd->b = b;
        cmd->c = c;
        cmd->d = d;
        SND_PushCommand(cmd);
    }
}
#pragma thumb reset
