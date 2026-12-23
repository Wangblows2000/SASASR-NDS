#include <nitro/types.h>

typedef struct {
    u8 pad0[0x14];
    u8 f14[4];
} UnkArg_02055060;

extern char data_0210902c[];
extern void *gScreenManager;
void Script_AddVramBlockSize(void);
void NNS_GfdDumpLnkTexVramManagerEx(void (*cb)(void), u32, u32 *);
u32 GX_GetSizeOfTex(void);
float _ffltu(u32 v);
s32 FX_Div(s32 a, s32 b);
s32 FX_Mul(s32 a, s32 b);
s32 OS_SPrintf(char *dst, const char *fmt, ...);
void ScreenManager_DebugPrintColour(void *, s32, s32, s32, u32, char *);
void ScriptVariant_SetInt(void *, s32);

#define U2F(x) ((x) != 0 ? 0.5f + _ffltu((x) << 12) : _ffltu((x) << 12) - 0.5f)

#pragma thumb on
void Script_DebugPrintVramUsage(void *unused, UnkArg_02055060 *arg)
{
    u32 val = 0;
    char buf[0x40];
    float f;
    NNS_GfdDumpLnkTexVramManagerEx(Script_AddVramBlockSize, 0, &val);
    f = U2F(GX_GetSizeOfTex());
    {
        s32 pct = 0x64000 - FX_Mul(FX_Div((s32)U2F(val), (s32)f), 0x64000);
        OS_SPrintf(buf, data_0210902c, pct >> 12);
    }
    ScreenManager_DebugPrintColour(gScreenManager, 0, 1, 0xbb, 0x00ffffff, buf);
    ScriptVariant_SetInt(arg->f14, 0);
}
#pragma thumb reset
