#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

extern UnkStruct_wlsingleton data_02117838;
BOOL func_02044088(UnkStruct_wlobj *p);
u32 func_02041f9c(u32 h);
BOOL func_02041f64(u32 h);
u32 func_02041f94(u32 h);
void func_020421b8(u32 h);
void func_02042138(u32 h, u8 aid);
void func_02043748(void *heap, void *ptr);
void func_020436c4(u32 heap, u32 ptr);
s32 func_020917f4(void);
void func_020916c4(void);

static inline void FreePeers(UnkStruct_wlobj *p, u8 aid) {
    UnkStruct_wlpeer *e = p->f3360[aid];
    if (e) {
        UnkStruct_wlpeer **head = (UnkStruct_wlpeer **)((u8 *)p + aid * 4 + 0x3360);
        do {
            *head = e->next[aid];
            e->f10 &= ~(1 << aid);
            if (*(volatile u16 *)&e->f10 == 0) {
                func_02043748(p->sub, e);
            }
        } while ((e = *head) != 0);
    }
}

void func_020451f0(s32 err, u32 a, u32 b, u16 aid) {
    UnkStruct_wlobj *p = data_02117838.f4;
    s32 bit;
    if (err) {
        func_02044088(p);
        return;
    }
    bit = 1 << aid;
    p->f3340 &= ~bit;
    if (func_02041f9c(p->h) & bit) {
        if (func_02041f64(p->h) && aid == func_02041f94(p->h)) {
            func_020421b8(p->h);
        } else {
            func_02042138(p->h, aid);
            FreePeers(p, aid);
            func_020436c4(p->f8, p->f3320[aid]);
            p->f3320[aid] = 0;
        }
    }
    if (b && !a) {
        if (func_020917f4() > 1) {
            func_020916c4();
        }
    }
}

#pragma thumb reset
