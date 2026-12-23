#include <nitro/types.h>

#pragma thumb on

typedef struct {
    void *f0;
} UnkWork_0212032c;

typedef struct {
    u32 f0;
    UnkWork_0212032c *f4;
} UnkStruct_0212032c;

typedef struct {
    u8 v[0x16];
} UnkName_020fdc28;

extern UnkStruct_0212032c sState_util_connection;
extern UnkName_020fdc28 data_020fdc28;
extern u8 data_0210e0c4[];
extern u8 data_0210e0d8[];
extern u8 data_0210e0f0[];
extern u8 data_0210e108[];
void GX_LoadOBJPltt(void);
void GX_LoadBG2Char(void);
void GX_LoadBGPltt(void);
void GX_LoadBG2Scr(void);
void DWCUtil_LoadGraphic(void *p, void (*cb)(void));
void *DWCUtil_LocalizePath(void *name);
void *DWCUtilFile_Load(void *p, s32 a, s32 b);
void DWCUtilGx_ShowPlanes(s32 a, s32 b);

#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)
#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)

void DWCUtilConnection_LoadGraphics(void) {
    UnkName_020fdc28 name = data_020fdc28;
    DWCUtil_LoadGraphic(data_0210e0c4, GX_LoadOBJPltt);
    DWCUtil_LoadGraphic(data_0210e0d8, GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210e0f0, GX_LoadBGPltt);
    DWCUtil_LoadGraphic(data_0210e108, GX_LoadBG2Scr);
    sState_util_connection.f4->f0 = DWCUtilFile_Load(DWCUtil_LocalizePath(&name), 0, 4);
    DWCUtilGx_ShowPlanes(1, 0x10);
    REG_DB_BG0CNT = (REG_DB_BG0CNT & ~3) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~3) | 3;
    REG_BG1CNT = (REG_BG1CNT & ~3) | 3;
    REG_BG2CNT = (REG_BG2CNT & ~3) | 3;
}

#pragma thumb reset
