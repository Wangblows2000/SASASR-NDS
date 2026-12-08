#include <nitro/types.h>
#include <w32/dwc.h>

#pragma thumb on

W32Peer *func_020999c4(u32 id);
s32 func_02094eb8(s32 type, u32 a, u32 b, u16 c, void *d, s32 e);
BOOL func_02096258(void);
u64 func_020d7dd8(void);

BOOL func_0209782c(u32 id, s32 type) {
    void *tmp;
    s32 flag;
    W32Peer *p;
    u64 t;
    if (type == 0xd) {
        tmp = func_020996c0()->unk680;
        flag = 1;
    } else {
        flag = 0;
    }
    p = func_020999c4(id);
    if (p == NULL) {
        return FALSE;
    }
    func_02094eb8(type, id, p->unk4, p->unkC, &tmp, flag);
    if (func_02096258()) {
        return FALSE;
    }
    t = func_020d7dd8();
    func_020996c0()->unk660 = t;
    return TRUE;
}

#pragma thumb reset
