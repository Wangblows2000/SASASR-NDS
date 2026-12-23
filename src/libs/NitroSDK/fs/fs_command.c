#include <nitro/types.h>
#include "libs/NitroSDK/fs/fs_command.h"
#include "libs/NitroSDK/fs/fs_file.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct UnkArc_020ca700 UnkArc_020ca700;
typedef struct UnkCmdA_020ca700 UnkCmdA_020ca700;
typedef struct UnkTbl_020ca700 UnkTbl_020ca700;

struct UnkArc_020ca700 {
    u8 pad0[0x24];
    UnkTbl_020ca700 *tbl; /* 0x24 */
};

typedef struct UnkArc_020ca700 Arc;

struct UnkTbl_020ca700 {
    s32 (*f0)(Arc *, FSFile *, u32, u32 *);
    s32 (*f1)(Arc *, FSFile *, u32, u32 *);
    s32 (*f2)(Arc *, FSFile *, u32, u32);
    s32 (*f3)(Arc *, FSFile *, u32);
    s32 (*f4)(Arc *, u32, u32, u32 *, u32);
    s32 (*f5)(Arc *, FSFile *, u32, u32, u32 *);
    s32 (*f6)(Arc *, FSFile *, u32, u32);
    s32 (*f7)(Arc *, FSFile *, u32, u32, u32 *);
    s32 (*f8)(Arc *, FSFile *);
    void (*f9)(Arc *);
    void (*f10)(Arc *);
    void (*f11)(Arc *);
    void (*f12)(Arc *);
    s32 (*f13)(Arc *, FSFile *, u32, u32, u32);
    s32 (*f14)(Arc *, FSFile *, u32 *, u32);
    s32 (*f15)(Arc *, FSFile *, u32 *);
    s32 (*f16)(Arc *, FSFile *, u32 *);
    void (*f17)(Arc *);
    void (*f18)(Arc *);
    s32 (*f19)(Arc *, u32 *);
    s32 (*f20)(Arc *, u32, u32, u32);
    s32 (*f21)(Arc *, u32, u32);
    s32 (*f22)(Arc *, u32, u32, u32, u32);
    s32 (*f23)(Arc *, u32, u32, u32);
    s32 (*f24)(Arc *, u32, u32, u32);
    s32 (*f25)(Arc *, u32, u32, u32);
    s32 (*f26)(Arc *, u32, u32);
    s32 (*f27)(Arc *, u32, u32, u32, u32);
    s32 (*f28)(Arc *, u32);
    void *f29;
    s32 (*f30)(Arc *, FSFile *);
    s32 (*f31)(Arc *, FSFile *, u32);
    s32 (*f32)(Arc *, FSFile *, u32, u32, u32);
    s32 (*f33)(Arc *, FSFile *);
    s32 (*f34)(Arc *, FSFile *, u32, u32);
};

struct UnkCmdA_020ca700 {
    u32 pad0[2];
    Arc *arc;   /* 0x08 */
    u32 flags;  /* 0x0c */
    u32 *args;  /* 0x10 */
};

#pragma thumb on

BOOL FSi_IsEventCommand(u32 cmd) {
    u32 c = cmd - 9;
    BOOL r = FALSE;
    if (c <= 26) {
        if ((1 << c) & 0x0400030f) {
            r = TRUE;
        } else {
            r = FALSE;
        }
    }
    return r;
}

#pragma thumb reset

/* queued command object (0x020ca658 area) */

#pragma thumb on

void FSi_ReleaseCommand(UnkCmd_020ca658 *o, s32 res) {
    u32 en = OS_DisableInterrupts();
    FSFile *owner = (FSFile *)o->owner;
    u32 cmd;
    if (owner != 0) {
        UnkCmd_020ca658 *n = (UnkCmd_020ca658 *)owner->arc;
        UnkCmd_020ca658 **pp = (UnkCmd_020ca658 **)&owner->arc;
        while (n != 0) {
            if (n == o) {
                *pp = o->next;
                break;
            }
            pp = &n->next;
            n = n->next;
        }
        o->next = 0;
    }
    cmd = (u8)(o->flags >> 8);
    if (!FSi_IsEventCommand(cmd) && owner != 0) {
        owner->queue.head = (OSThread *)cmd;
        owner->queue.tail = (OSThread *)res;
    }
    o->result = res;
    o->flags &= ~0xcf;
    OS_WakeupThread((OSThreadQueue *)o->queue);
    OS_RestoreInterrupts(en);
}

#pragma thumb reset

/* queued command object (0x020ca658 area) */

#pragma thumb on

s32 FSi_WaitForArchiveCompletion(FSFile *o, s32 res) {
    if (res == 0x100) {
        u32 en = OS_DisableInterrupts();
        while (!(o->stat & 8)) {
            OS_SleepThread((s32)((u8 *)&o->queue));
        }
        OS_RestoreInterrupts(en);
        o->stat &= ~8;
        res = o->error;
    }
    return res;
}

#pragma thumb reset

/* queued command object (0x020ca658 area) */

#pragma thumb on

s32 FSi_InvokeCommand(FSFile *o, u32 cmd) {
    Arc *arc = ((UnkCmdA_020ca700 *)o)->arc;
    UnkTbl_020ca700 *t = arc->tbl;
    s32 res;
    u32 *a;

    if (cmd >= 35) {
        res = 4;
    } else if (((void **)t)[cmd] == 0) {
        res = 4;
    } else {
        switch (cmd) {
        case 0:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f0(arc, o, a[0], &a[1]);
            break;
        case 1:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f1(arc, o, a[0], &a[1]);
            break;
        case 2:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f2(arc, o, a[0], a[1]);
            break;
        case 3:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f3(arc, o, a[0]);
            break;
        case 4:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f4(arc, a[0], a[1], &a[2], a[3]);
            break;
        case 5:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f5(arc, o, a[0], a[1], &a[2]);
            break;
        case 6:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f6(arc, o, a[0], a[1]);
            break;
        case 7:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f7(arc, o, a[1], a[2], &a[0]);
            break;
        case 8:
            res = t->f8(arc, o);
            break;
        case 9:
            t->f9(arc);
            return 0;
        case 10:
            t->f10(arc);
            return 0;
        case 11:
            t->f11(arc);
            return 0;
        case 12:
            t->f12(arc);
            return 0;
        case 13:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f13(arc, o, a[0], a[1], a[2]);
            break;
        case 14:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f14(arc, o, &a[0], a[1]);
            break;
        case 15:
            res = t->f15(arc, o, ((UnkCmdA_020ca700 *)o)->args);
            break;
        case 16:
            res = t->f16(arc, o, ((UnkCmdA_020ca700 *)o)->args);
            break;
        case 17:
            t->f17(arc);
            return 0;
        case 18:
            t->f18(arc);
            return 0;
        case 19:
            res = t->f19(arc, ((UnkCmdA_020ca700 *)o)->args);
            break;
        case 20:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f20(arc, a[0], a[1], a[2]);
            break;
        case 21:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f21(arc, a[0], a[1]);
            break;
        case 22:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f22(arc, a[0], a[1], a[2], a[3]);
            break;
        case 23:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f23(arc, a[0], a[1], a[2]);
            break;
        case 24:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f24(arc, a[0], a[1], a[2]);
            break;
        case 25:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f25(arc, a[0], a[1], a[2]);
            break;
        case 26:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f26(arc, a[0], a[1]);
            break;
        case 27:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f27(arc, a[0], a[1], a[2], a[3]);
            break;
        case 28:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f28(arc, a[0]);
            break;
        case 30:
            res = t->f30(arc, o);
            break;
        case 31:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f31(arc, o, a[0]);
            break;
        case 32:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f32(arc, o, a[0], a[1], a[2]);
            break;
        case 33:
            res = t->f33(arc, o);
            break;
        case 34:
            a = ((UnkCmdA_020ca700 *)o)->args;
            res = t->f34(arc, o, a[0], a[1]);
            break;
        default:
            res = 4;
            break;
        }
    }
    if (!FSi_IsEventCommand(cmd)) {
        if (((UnkCmdA_020ca700 *)o)->flags & 4) {
            res = FSi_WaitForArchiveCompletion(o, res);
        } else if (res != 0x100) {
            FSi_ReleaseCommand((UnkCmd_020ca658 *)o, res);
        }
    }
    return res;
}

#pragma thumb reset

