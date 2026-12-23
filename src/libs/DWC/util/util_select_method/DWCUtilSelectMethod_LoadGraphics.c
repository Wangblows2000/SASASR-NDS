#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 f0;
    void *f4;
} UnkStruct_02120334;

typedef struct {
    u8 v[0x16];
} UnkName_020fdc6c;

extern UnkStruct_02120334 sWork_util_select_method;
extern UnkName_020fdc6c data_020fdc6c;
extern u8 data_0210e134[];
extern u8 data_0210e14c[];
extern u8 data_0210e164[];
void GX_LoadBG2Char(void);
void GX_LoadBGPltt(void);
void GX_LoadBG2Scr(void);
void DWCUtil_LoadGraphic(void *p, void (*cb)(void));
void *DWCUtil_LocalizePath(void *name);
void *DWCUtilFile_Load(void *p, s32 a, s32 b);

#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)
#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

void DWCUtilSelectMethod_LoadGraphics(void) {
    UnkName_020fdc6c name = data_020fdc6c;
    DWCUtil_LoadGraphic(data_0210e134, GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210e14c, GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210e164, GX_LoadBG2Scr);
    sWork_util_select_method.f4 = DWCUtilFile_Load(DWCUtil_LocalizePath(&name), 0, 4);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 3;
    REG_BG2CNT = (REG_BG2CNT & ~3) | 3;
}

#pragma thumb reset
