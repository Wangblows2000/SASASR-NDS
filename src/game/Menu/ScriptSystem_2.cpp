// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>
#include "game/Menu/ScriptSystem.h"
#include "engine/Script/ScriptHeap.h"
#include "engine/Script/ScriptVm.h"
#include "game/Menu/ScriptManager.h"
#include "game/Menu/ScriptPad.h"
#include "libs/MSL/common/string.h"
#include "libs/NitroSDK/os/os_printf.h"

typedef struct A2_Script_WrapInControlChars A2_Script_WrapInControlChars;
typedef struct H553 H553;
typedef struct UnkBuf_02055460 UnkBuf_02055460;
typedef struct UnkStr_020554a0 UnkStr_020554a0;

struct UnkBuf_02055460 {
    u8 pad0[4];
    u32 cap;       /* 0x04 */
    char *str;     /* 0x08 */
};

struct H553 { u32 v; };

struct UnkStr_020554a0 { u8 pad0[8]; char *buf; };

struct A2_Script_WrapInControlChars { u8 pad[0xc]; u32 *val; };

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

void Script_ReceiveMessages(UnkObj_02055368 *o, UnkArg_02055368 *p1) {
    ScriptVariant t;
    t.value = 0;
    t.type = 0;
    if (ScriptManager_GetMessages(o->sub->item->f0, &t)) {
        ScriptVariant_Assign(p1->f14, (u8 *)&t);
    } else if (p1->count > 0 && p1->val[0] == 1) {
        o->state = 2;
        ScriptVariant_SetInt(p1->f14, 0);
    } else {
        ScriptVariant_Assign(p1->f14, (u8 *)&kScriptNil);
    }
    ScriptVariant_dtor((s32)&t);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

/* 8-byte tagged value {data, type}; ScriptVariant_dtor is its destructor,
   ScriptVariant_Assign(dst, src) assigns it into a menu item slot */

#pragma thumb on

extern "C" void *_ZnwmPv(u32 size, void *heap);

void Script_CreateString(s32 p0, UnkStruct_w15arg *p1) {
    ScriptVariant t;
    void *h = ((void * (*)(s32, s32))ScriptHeap_Alloc)(0xc, 0);
    ScriptString *x = (ScriptString *)_ZnwmPv(0xc, h);
    if (x != NULL) {
        s32 v = p1->val[0];
#ifdef PLATFORM_DC
        if (v == 12) v = 16;    /* the buffers for names of players also hold those of computer racers */
#endif
        x->vtable = (void **)ScriptString_vtable;
        x->capacity = v;
        x->text = (char *)((void * (*)(s32, s32))ScriptHeap_Alloc)(v, 0);
        OS_SPrintf(x->text, data_02109048);
    }
    t.type = 7;
    (*(H553 *)&t.value).v = (u32)h;
    ((void (*)(H553, s32))ScriptValue_AddRef)((*(H553 *)&t.value), 7);
    ScriptVariant_Assign(p1->f14, (u8 *)&t);
    ScriptVariant_dtor((s32)&t);
}

struct Obj_02055428 {
    virtual void v0();
    virtual void v1();
};

struct Arg_02055428_Script_DestroyString {
    u8 pad[0xc];
    Obj_02055428 **val;
};

extern "C" void Script_DestroyString(s32 p0, Arg_02055428_Script_DestroyString *p1) {
    Obj_02055428 *o = p1->val[0];
    o->v1();
    ScriptHeap_Free((s32)o);
}

s32 ScriptString_dtor(u8 *p0) {
    *(u32 *)p0 = (u32)ScriptString_vtable;
    ScriptHeap_Free(*(u32 *)((u8 *)p0 + 0x8));
    *(u32 *)((u8 *)p0 + 0x8) = 0;
    return (s32)p0;
}

void Script_unk_0205545c(void) {
}

void Script_CopyString(s32 p0, UnkArg_02055460 *p1) {
    UnkBuf_02055460 *b;
    char *s;
    s = (char *)p1->val[1];
    b = (UnkBuf_02055460 *)p1->val[0];
    if (strlen(s) < b->cap) {
        OS_SPrintf(b->str, data_02109064, s);
    }
}

void Script_WrapInControlChars(s32 p0, A_Script_WrapInControlChars *p1) {
OS_SPrintf(((B *)p1->val[0])->str, data_02109068, 1, ((A2_Script_WrapInControlChars *)p1)->val[1], 7);
}

void Script_FormatString(s32 p0, UnkArg_020554a0 *p1) {
    UnkStr_020554a0 *dst = (UnkStr_020554a0 *)p1->args[0];
    const char *fmt = p1->args[1];
    s32 k = 0;
    s32 len = strlen(fmt);
    s32 i;
    for (i = 0; i < len; i++) {
        if (len - i - 3 >= 0 && fmt[i] == '{' && fmt[i + 1] >= '0' && fmt[i + 1] <= '9' && fmt[i + 2] == '}') {
            s32 n = fmt[i + 1] - '0';
            u32 j;
            char **a;
            i += 2;
            for (j = 0; j < strlen((a = p1->args)[n + 2]); j++) {
                dst->buf[k++] = a[n + 2][j];
            }
        } else {
            dst->buf[k++] = fmt[i];
        }
    }
    dst->buf[k] = 0;
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_RemoveLastChar(s32 p0, UnkStruct_w15arg *p1) {
    char *s = (char *)p1->val[0];
    s[(u32)(strlen(s) - 1)] = 0;
    ScriptVariant_SetString((ScriptVariant *)p1->f14, (s32)s);
}

void Script_SetChar(s32 p0, u8 *p1) {
    s32 t0 = *(u32 *)((u8 *)p1 + 0xc);
    s32 t1 = *(u32 *)((u8 *)*(u32 *)((u8 *)p1 + 0xc) + 0x4);
    if (t1 < 0) {
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
        return;
    }
    s32 t2 = *(u32 *)t0;
    s32 t3 = *(u32 *)((u8 *)t0 + 0x8);
    s32 t4 = strlen((const char *)(*(u32 *)t0));
    if (t1 >= t4) {
        ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
        return;
    }
    *(u8 *)((u8 *)t2 + t1) = *(s8 *)((u8 *)t3 + 0);
}

void Script_GetStringLength(s32 p0, u8 *p1) {
    s32 t0 = strlen((const char *)(*(u32 *)*(u32 *)((u8 *)p1 + 0xc)));
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), t0);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_ToUpper(s32 p0, UnkStruct_w15arg *p1) {
    char *s = (char *)p1->val[0];
    char *p = s;
    if (*p != 0) {
        do {
            char c = *p;
            if (c >= 'a' && c <= 'z') {
                *p = c - 0x20;
            }
            p++;
        } while (*p != 0);
    }
    ScriptVariant_SetString((ScriptVariant *)p1->f14, (s32)s);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_FormatTime(s32 p0, UnkStruct_w15arg *p1) {
    char buf[0x20];
    u32 t = *(u32 *)p1->val;
    u32 frac = (u32)(100.0f * ((float)(t % 60) / 60.0f));
    u32 m = t / 3600;
    u32 s = (t % 3600) / 60;
    OS_SPrintf(buf, data_02109070, m, s, frac);
    ScriptVariant_SetRefString(p1->f14, ((u32 (*)(const char *))VMRefString_Create)(buf));
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_IsStringBlank(s32 p0, UnkStruct_w15arg *p1) {
    char *s = (char *)p1->val[0];
    do {
        if (*s > 0x20 && *s != 0x7f) {
            ScriptVariant_SetInt(p1->f14, 0);
            return;
        }
        s++;
    } while (*s != 0);
    ScriptVariant_SetInt(p1->f14, 1);
}

void Script_UsesMetricUnits(s32 p0, s32 p1) {
    ScriptVariant_SetInt(((u8 *)p1 + 0x14), 0);
}

#pragma thumb reset

