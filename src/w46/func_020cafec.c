#include <nitro/types.h>
#include <w46/fs.h>
#include <w46/cmd.h>

#pragma thumb on

typedef struct {
    u8 pad0[8];
    UnkArc_020cabbc *arc; /* 0x08 */
    u8 pad0c[0x48 - 0x0c];
} UnkFile_020cafec;

u32 func_020d83fc(void);
void func_020d8410(u32 old);
BOOL func_020cb064(UnkArc_020cabbc *arc);
void func_020cb0d4(UnkArc_020cabbc *arc);
void func_020ca658(UnkCmd_020ca658 *o, s32 res);
void func_020cb280(UnkFile_020cafec *f);
s32 func_020ca700(UnkFile_020cafec *f, u32 cmd);

static inline BOOL isLoaded_020cafec(UnkArc_020cabbc *arc) {
    BOOL r;
    if (arc->flags & 2) {
        r = TRUE;
    } else {
        r = FALSE;
    }
    return r;
}

BOOL func_020cafec(UnkArc_020cabbc *arc) {
    u32 en = func_020d83fc();
    if (isLoaded_020cafec(arc) != FALSE) {
        UnkFile_020cafec f;
        BOOL susp = func_020cb064(arc);
        UnkCmd_020ca658 *p;
        p = arc->cmds;
        arc->flags |= 0x80;
        while (p != 0) {
            UnkCmd_020ca658 *next = p->next;
            func_020ca658(p, 3);
            p = next;
        }
        arc->cmds = 0;
        if (susp) {
            func_020cb0d4(arc);
        }
        func_020cb280(&f);
        f.arc = arc;
        func_020ca700(&f, 0x12);
        arc->flags &= ~0xa2;
    }
    func_020d8410(en);
    return TRUE;
}

#pragma thumb reset
