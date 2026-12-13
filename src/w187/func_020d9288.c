#include <nitro/types.h>

typedef struct {
    u32 next;
    u32 id;
    u32 a;
    u32 b;
    u32 c;
    u32 d;
} W187SndCmd;

W187SndCmd *func_020d941c(u32 flags);
void func_020d947c(W187SndCmd *cmd);

#pragma thumb on
void func_020d9288(u32 id, u32 a, u32 b, u32 c, u32 d) {
    W187SndCmd *cmd = func_020d941c(1);
    if (cmd != NULL) {
        cmd->id = id;
        cmd->a = a;
        cmd->b = b;
        cmd->c = c;
        cmd->d = d;
        func_020d947c(cmd);
    }
}
#pragma thumb reset
