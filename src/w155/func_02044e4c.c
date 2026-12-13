#include <nitro/types.h>
#include <w55/wlobj.h>

#pragma thumb on

typedef struct {
    u32 pad : 12;
    u32 mask : 4;
    u32 size : 16;
} UnkMsg_02044e4c;

u32 func_0209a268(u32 mask, const UnkMsg_02044e4c *m, u32 size);
BOOL func_02044088(UnkStruct_wlobj *p);
void func_02044104(UnkStruct_wlobj *p);
BOOL func_0209a0c0(u8 aid);
UnkStruct_wlpeer *func_02043720(void *heap, u32 size);
void func_020d5208(const void *src, void *dst, u32 n);

BOOL func_02044e4c(UnkStruct_wlobj *p, const UnkMsg_02044e4c *m, s32 flag) {
    u8 ret;
    ret = TRUE;
    if (flag == 0) {
        p->f3358 = ret;
        if (m->mask != func_0209a268(m->mask, m, m->size)) {
            if (func_02044088(p)) {
                func_02044104(p);
            }
            ret = FALSE;
        }
        p->f3358 = 0;
    } else {
        u32 i;
        u32 mask;
        for (i = 0; i < 4; i++) {
            if ((m->mask & (1 << i)) && p->f3360[i] == 0) {
                func_0209a0c0(i);
            }
        }
        mask = m->mask;
        if (mask) {
            UnkStruct_wlpeer *q = func_02043720(p->sub, m->size + 0x14);
            q->f10 = mask;
            q->f12 = 0;
            func_020d5208(m, &q->f14, m->size);
            for (i = 0; i < 4; i++) {
                q->next[i] = 0;
                if (mask & (1 << i)) {
                    if (p->f3360[i] == 0) {
                        p->f3360[i] = q;
                    } else {
                        UnkStruct_wlpeer *e = p->f3360[i];
                        while (e->next[i]) {
                            e = e->next[i];
                        }
                        e->next[i] = q;
                    }
                }
            }
        }
    }
    return ret;
}

#pragma thumb reset
