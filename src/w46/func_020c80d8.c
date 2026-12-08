#include <nitro/types.h>

#pragma thumb on

void *func_020c699c(void *handle, int idx, int prio);
void *func_020c6a84(int idx, void *player);
int func_020c7a6c(u32 bank, u32 flags, void *heap, u32 b, u32 *c);
void func_020c6a04(void *player);
void func_020c6a0c(void *player, void *data, u32 ofs, u32 bank);
void func_020c678c(void *handle, u32 vol);
void func_020c679c(void *handle, u32 prio);
void func_020c67ec(void *handle, u32 a, u32 b);

BOOL func_020c80d8(void *handle, int idx, u32 bank, int prio, u8 *info, u8 *data, u32 g, u32 h) {
    u32 res;
    void *player = func_020c699c(handle, idx, prio);
    if (player == 0) {
        return FALSE;
    }
    if (func_020c7a6c(bank, 6, func_020c6a84(idx, player), 0, &res) != 0) {
        func_020c6a04(player);
        return FALSE;
    }
    func_020c6a0c(player, data + *(u32 *)(data + 0x18), *(u32 *)info, res);
    func_020c678c(handle, info[6]);
    func_020c679c(handle, info[7]);
    func_020c67ec(handle, g, h);
    return TRUE;
}

#pragma thumb reset
