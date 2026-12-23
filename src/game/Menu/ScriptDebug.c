#include <nitro/types.h>
#include "game/Menu/ScriptDebug.h"
#include "engine/Script/ScriptVm.h"
#include "game/Main/MainLoop.h"
#include "game/Menu/ScreenManager.h"
#include "game/Menu/ScriptPad.h"
#include "libs/MSL/common/printf.h"
#include "libs/MSL/common/strtold.h"
#include "libs/MSL/common/strtoul.h"
#include "libs/NitroSDK/fx/fx.h"
#include "libs/NitroSDK/fx/fx_cp.h"
#include "libs/NitroSDK/gx/gx_vramcnt.h"
#include "libs/NitroSDK/os/os_printf.h"
#include "libs/NitroSystem/gfd/gfd_LinkedListTexVramMan.h"
#include "libs/Runtime/fp/f_itof.h"

#pragma thumb on
void Script_FormatArgs(const char **args, char *out, s32 size)
{
    const char *fmt = args[0];
    char *end = out + size - 1;
    s32 k = 1;
    char buf[0x40];
    char spec[0x40];

    while (*fmt != 0) {
        if (out == end) {
            break;
        }
        char c = *fmt++;
        char *p;
        char *q;
        if (c != '%') {
            *out++ = c;
            continue;
        }
        if (*fmt == '%') {
            *out++ = '%';
            fmt++;
            continue;
        }
        p = spec;
        *p++ = '%';
        do {
            c = *fmt++;
            *p++ = c;
        } while (c < 'a' || c > 'z');
        *p = 0;
        buf[0] = 0;
        switch (c) {
        case 'd':
            sprintf(buf, spec, ((s32 (*)(const char *))atoi)(args[k]));
            break;
        case 'i':
            sprintf(buf, spec, ((s32 (*)(const char *))atoi)(args[k]));
            break;
        case 'f':
            sprintf(buf, spec, ((double (*)(const char *))atof)(args[k]));
            break;
        case 's':
            sprintf(buf, spec, args[k]);
            break;
        case 'x':
            sprintf(buf, spec, ((s32 (*)(const char *))atoi)(args[k]));
            break;
        }
        for (q = buf; *q != 0 && out != end;) {
            *out++ = *q++;
        }
        k++;
    }
    *out = 0;
}
#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_DebugPrint(s32 p0, UnkStruct_w15arg *p1) {
    u8 buf[0x200];
    Script_FormatArgs((const char **)p1->val, buf, sizeof(buf));
    ScriptVariant_SetInt(p1->f14, 0);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_DebugPrintAt(s32 p0, UnkStruct_w15arg *p1) {
    u8 buf[0x40];
    s32 *v;
    Script_FormatArgs((const char **)&p1->val[3], buf, 0x200);
    v = p1->val;
    ((void (*)(void *, u8, u8, u8, void *))ScreenManager_DebugPrint)(gScreenManager, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], buf);
    ScriptVariant_SetInt(p1->f14, 0);
}

#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_DebugPrintAtColour(s32 p0, UnkStruct_w15arg *p1) {
    u8 buf[0x40];
    s32 *v;
    Script_FormatArgs((const char **)&p1->val[4], buf, 0x200);
    v = p1->val;
    ((void (*)(void *, u8, u8, u8, s32, void *))ScreenManager_DebugPrintColour)(gScreenManager, (*(s32 **)((u8 *)p1 + 0xc))[0], v[1], v[2], v[3], buf);
    ScriptVariant_SetInt(p1->f14, 0);
}

void Script_AddVramBlockSize(s32 p0, s32 p1, u8 *p2) {
    *(u32 *)p2 = (*(u32 *)p2 + (s32)p1);
}

#pragma thumb reset

#define U2F(x) ((x) != 0 ? 0.5f + ((float (*)(u32))_ffltu)((x) << 12) : ((float (*)(u32))_ffltu)((x) << 12) - 0.5f)

#pragma thumb on
void Script_DebugPrintVramUsage(void *unused, UnkArg_02055060 *arg)
{
    u32 val = 0;
    char buf[0x40];
    float f;
    NNS_GfdDumpLnkTexVramManagerEx((s32)Script_AddVramBlockSize, 0, (s32)&val);
    f = U2F(((u32 (*)(void))GX_GetSizeOfTex)());
    {
        s32 pct = 0x64000 - FX_Mul(((s32 (*)(s32, s32))FX_Div)((s32)U2F(val), (s32)f), 0x64000);
        OS_SPrintf(buf, data_0210902c, pct >> 12);
    }
    ((void (*)(void *, s32, s32, s32, u32, char *))ScreenManager_DebugPrintColour)(gScreenManager, 0, 1, 0xbb, 0x00ffffff, buf);
    ScriptVariant_SetInt(arg->f14, 0);
}
#pragma thumb reset

/* menu/option callback argument (2nd param of the 0205xxxx callbacks) */

#pragma thumb on

void Script_unk_02055128(s32 p0, UnkStruct_w15arg *p1) {
    u8 buf[0x40];
    ((void (*)(void *, u8, u8, u8, s32, void *))ScreenManager_DebugPrintColour)(gScreenManager, 0, 3, 0xaf, 0xffffff, buf);
    ScriptVariant_SetInt(p1->f14, 0);
}

void Script_unk_0205515c(s32 p0, s32 p1) {
    if ((s32)data_0210903c != 0) {
        s32 t0 = ((s32 (*)())VMRefString_Create)(data_0210903c);
        ScriptVariant_SetRefString(((u8 *)p1 + 0x14), t0);
        return;
    }
    ScriptVariant_Assign(((u8 *)p1 + 0x14), ((u8 *)&kScriptNil));
}

#pragma thumb reset

