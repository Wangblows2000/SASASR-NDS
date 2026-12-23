#include <nitro/types.h>

#pragma thumb on

#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

extern char data_0210db14[];
extern char *kMessageFiles_util_boot[];
extern void *gDWCUtilMessages;
extern char data_0210db24[];
extern char data_0210db38[];
extern char data_0210db4c[];
extern char data_0210db60[];
extern char data_0210db74[];
extern char data_0210db8c[];
extern char data_0210dba4[];
extern char data_0210dbbc[];
extern char data_0210dbd4[];
extern char data_0210dbec[];
extern char data_0210dc04[];
extern char data_0210dc18[];

void DWCUtilConfig_Create(void);
void DWCUtilMessage_Init(void);
void DWCUtilCursor_Init(void);
void DWCUtilHeadline_Init(void);
void DWCUtil_InitTopMessage(void);
s32 DWCUtil_GetLanguage(void);
BOOL DWCUtil_HasOption(s32 a);
void *DWCUtilMessage_Load(char *name);
void *DWCUtil_LocalizePath(char *name);
void DWCUtilCell_LoadBank(s32 a, void *p);
void DWCUtil_LoadGraphic(char *name, void (*cb)(void));
s32 DWCUtil_GetStartMenu(void);
void DWCUtilGx_ShowPlanes(s32 a, s32 b);
void DWCUtil_SetState(void (*fn)(void));
void GXS_LoadBG1Char(void);
void GXS_LoadBGPltt(void);
void GXS_LoadOBJ(void);
void GXS_LoadOBJPltt(void);
void GX_LoadBG2Char(void);
void GX_LoadBGPltt(void);
void GX_LoadOBJ(void);
void GX_LoadOBJPltt(void);
void GXS_LoadBG1Scr(void);
void DWCUtilBoot_StartFadeIn(void);

void DWCUtilBoot_Init(void) {
    char *name;

    DWCUtilConfig_Create();
    DWCUtilMessage_Init();
    DWCUtilCursor_Init();
    DWCUtilHeadline_Init();
    DWCUtil_InitTopMessage();
    if (DWCUtil_GetLanguage() == 1 && DWCUtil_HasOption(2)) {
        name = data_0210db14;
    } else {
        name = kMessageFiles_util_boot[DWCUtil_GetLanguage()];
    }
    gDWCUtilMessages = DWCUtilMessage_Load(name);
    DWCUtilCell_LoadBank(1, DWCUtil_LocalizePath(data_0210db24));
    DWCUtilCell_LoadBank(0, DWCUtil_LocalizePath(data_0210db38));
    DWCUtil_LoadGraphic(data_0210db4c, GXS_LoadBG1Char);
    DWCUtil_LoadGraphic(data_0210db60, GXS_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210db74, GXS_LoadOBJ);
    DWCUtil_LoadGraphic(data_0210db8c, GXS_LoadOBJPltt);
    DWCUtil_LoadGraphic(data_0210dba4, GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210dbbc, GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210dbd4, GX_LoadOBJ);
    DWCUtil_LoadGraphic(data_0210dbec, GX_LoadOBJPltt);
    switch (DWCUtil_GetStartMenu()) {
    case 0:
        DWCUtil_LoadGraphic(data_0210dc04, GXS_LoadBG1Scr);
        break;
    case 1:
        DWCUtil_LoadGraphic(data_0210dc18, GXS_LoadBG1Scr);
        break;
    }
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | 3);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 3);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 3);
    DWCUtilGx_ShowPlanes(1, 2);
    DWCUtilGx_ShowPlanes(0, 2);
    DWCUtil_SetState(DWCUtilBoot_StartFadeIn);
}

#pragma thumb reset
