#include <nitro/types.h>

#pragma thumb on

void func_020d5040(u32 v, void *dst, u32 size);
void func_020d50b8(u32 v, void *dst, u32 size);
void func_020d5058(const void *src, void *dst, u32 size);
BOOL func_020d2ab4(const void *name, u8 *dst, BOOL big);
s32 func_020d2b7c(const u16 *s);

typedef struct {
    u32 pad0;
    const u16 *name;
    const void *text;
    const void *icon;
    const void *pal;
    u32 ggid;
    u8 nplayers;
} UnkStruct_020d29fc;

void func_020d29fc(u8 *work, UnkStruct_020d29fc *p, const void *user) {
    BOOL e1;
    BOOL e2;
    func_020d5040(0, work, 0x4c0);
    work[0x4b2] = 0;
    e1 = TRUE;
    if (func_020d2ab4(p->icon, work, TRUE)) {
        e1 = FALSE;
    }
    e2 = FALSE;
    if (!func_020d2ab4(p->pal, work, FALSE)) {
        e2 = TRUE;
    }
    if ((e1 | e2) != 0) {
        work[0x4b2] = 1;
        func_020d50b8(0, work, 0x220);
    }
    *(u32 *)(work + 0x4b8) = p->ggid;
    if (user != NULL) {
        func_020d5058(user, work + 0x220, 0x16);
    }
    work[0x236] = p->nplayers;
    {
        u32 n = func_020d2b7c(p->name) * 2;
        func_020d5058(p->name, work + 0x238, (u16)n);
    }
    func_020d5058(p->text, work + 0x298, 0xc0);
    work[0x358] = 1;
    *(u16 *)(work + 0x35a) = 1;
    *(u16 *)(work + 0x4b0) = 1;
}

#pragma thumb reset
