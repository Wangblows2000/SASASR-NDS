#include <nitro/types.h>

typedef struct {
    u8 *cmd;
    u32 *param;
    u32 *bottom;
    u32 length;
    BOOL flag;
} UnkStruct_020ce5ac;

u32 func_020ce5ac(UnkStruct_020ce5ac *p) {
    if (p->bottom == (u32 *)p->cmd) {
        return 0;
    }
    switch ((u32)p->cmd & 3) {
    case 0:
        return (u32)p->cmd - (u32)p->bottom;
    case 1:
        *p->cmd++ = 0;
    case 2:
        *p->cmd++ = 0;
    case 3:
        *p->cmd++ = 0;
    }
    if (p->flag) {
        *p->param++ = 0;
        p->flag = 0;
    }
    p->cmd = (u8 *)p->param;
    return (u32)p->param - (u32)p->bottom;
}
