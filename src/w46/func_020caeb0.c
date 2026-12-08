// bss: 0x0212924c-0x0212925c
#include <nitro/types.h>
#include <w46/fs.h>

#pragma thumb on

UnkFsCur_0212924c data_0212924c = {0};
extern char data_0212925c[16][16];
u32 func_020d83fc(void);
void func_020d8410(u32 old);
UnkArc_020cabbc *func_020cabbc(const char *name, u32 len);
void func_020dac84(char *dst, const char *src, u32 n);
void func_020d86f4(void);

BOOL func_020caeb0(UnkArc_020cabbc *arc, const char *name, u32 len) {
    BOOL ret = FALSE;
    u32 en = func_020d83fc();
    if (func_020cabbc(name, len) == 0) {
        UnkArc_020cabbc *p = data_0212924c.list;
        UnkArc_020cabbc **pp = &data_0212924c.list;
        while (p != 0) {
            pp = &p->next;
            p = p->next;
        }
        *pp = arc;
        if (len <= 3) {
            arc->name = 0;
            func_020dac84((char *)&arc->name, name, len + 1);
        } else if (len <= 15) {
            int i;
            for (i = 0;; i++) {
                if (i >= 16) {
                    func_020d86f4();
                } else if (data_0212925c[i][0] == 0) {
                    char *s = data_0212925c[i];
                    func_020dac84(s, name, len + 1);
                    arc->name = (u32)s;
                    break;
                }
            }
        } else {
            func_020d86f4();
        }
        arc->flags |= 1;
        ret = TRUE;
    }
    func_020d8410(en);
    return ret;
}

void func_020caf48(UnkArc_020cabbc *arc) {
    if (arc == data_0212924c.list) {
        func_020d86f4();
    }
    if (arc->name != 0) {
        u32 en = func_020d83fc();
        UnkArc_020cabbc *p = data_0212924c.list;
        UnkArc_020cabbc **pp = &data_0212924c.list;
        while (p != 0) {
            if (p == arc) {
                *pp = p->next;
                break;
            }
            pp = &p->next;
            p = p->next;
        }
        if (((s8 *)arc)[3] != 0) {
            *(char *)arc->name = 0;
        }
        arc->name = 0;
        arc->next = 0;
        arc->flags &= ~1;
        if (data_0212924c.arc == arc) {
            data_0212924c.arc = 0;
        }
        func_020d8410(en);
    }
}

#pragma thumb reset
