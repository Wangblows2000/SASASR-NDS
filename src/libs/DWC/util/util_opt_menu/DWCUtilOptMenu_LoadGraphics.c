#include <nitro/types.h>

#pragma thumb on

#define REG_DB_BG0CNT (*(vu16 *)0x04001008)
#define REG_DB_BG1CNT (*(vu16 *)0x0400100a)
#define REG_BG1CNT (*(vu16 *)0x0400000a)
#define REG_BG2CNT (*(vu16 *)0x0400000c)

typedef struct {
    char s[0x16];
} UnkName16_0208044c;

typedef struct {
    char s[0x17];
} UnkName17_0208044c;

typedef struct {
    u64 id;
    u32 x8[3];
} UnkId_0208044c;

typedef struct {
    u32 x0;
    void *x4;
} UnkStruct_021202c8;

extern UnkName16_0208044c data_020fd954;
extern UnkName17_0208044c data_020fd96c;
extern char data_0210dcf4[];
extern char data_0210dd0c[];
extern UnkStruct_021202c8 sWork_util_opt_menu;

void DWCUtil_LoadGraphic(char *name, void (*cb)(void));
void *DWCUtil_LocalizePath(char *name);
void *DWCUtilFile_Load(void *res, s32 a, s32 b);
void DWCi_BM_GetWiFiInfo(UnkId_0208044c *id);
void MI_CpuCopy8(const void *src, void *dst, u32 n);
void DC_FlushRange(const void *addr, u32 size);
void GX_LoadBGPltt(void *p, s32 a, u32 size);
void DWCUtilFile_Unload(void *p);
void GX_LoadBG2Char(void);
void GX_LoadBG2Scr(void);

void DWCUtilOptMenu_LoadGraphics(void) {
    UnkName16_0208044c n1 = data_020fd954;
    UnkName17_0208044c n2 = data_020fd96c;
    UnkId_0208044c id;
    u8 *p;
    s32 i;
    u8 *src;
    u8 *dst;

    DWCUtil_LoadGraphic(data_0210dcf4, GX_LoadBG2Char);
    DWCUtil_LoadGraphic(data_0210dd0c, GX_LoadBG2Scr);
    sWork_util_opt_menu.x4 = DWCUtilFile_Load(DWCUtil_LocalizePath(n2.s), 0, 4);
    p = DWCUtilFile_Load(DWCUtil_LocalizePath(n1.s), 0, 4);
    DWCi_BM_GetWiFiInfo(&id);
    if (id.id == 0) {
        src = p + 0xc0;
        dst = p + 0x40;
        for (i = 0; i < 2; i++) {
            MI_CpuCopy8(src, dst, 0x20);
            src += 0x20;
            dst += 0x20;
        }
    }
    DC_FlushRange(p, 0x200);
    GX_LoadBGPltt(p, 0, 0x200);
    DWCUtilFile_Unload(p);
    REG_DB_BG0CNT = (u16)((REG_DB_BG0CNT & ~3) | 3);
    REG_DB_BG1CNT = (u16)((REG_DB_BG1CNT & ~3) | 3);
    REG_BG1CNT = (u16)((REG_BG1CNT & ~3) | 3);
    REG_BG2CNT = (u16)((REG_BG2CNT & ~3) | 3);
}

#pragma thumb reset
