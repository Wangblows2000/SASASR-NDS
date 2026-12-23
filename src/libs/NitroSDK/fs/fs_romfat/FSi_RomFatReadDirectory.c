#include <nitro/types.h>

#pragma thumb on

typedef struct UnkEntry_020cbe38 {
    u32 arc;         /* 0x00 */
    u16 ownId;       /* 0x04 */
    u16 index;       /* 0x06 */
    u32 pos;         /* 0x08 */
    u32 isDir;       /* 0x0c */
    u32 nameLen;     /* 0x10 */
    char name[128];  /* 0x14 */
} UnkEntry_020cbe38;

typedef struct UnkFat_020cbe38 {
    u32 f0;
    u32 fatOfs;  /* 0x4 */
    u32 fatSize; /* 0x8 */
} UnkFat_020cbe38;

typedef struct UnkArc_020cbe38 {
    u8 pad0[0x20];
    UnkFat_020cbe38 *fat; /* 0x20 */
} UnkArc_020cbe38;

typedef struct UnkRd_020cbe38 {
    UnkEntry_020cbe38 *entry; /* 0x30 */
    u32 skip;                 /* 0x34 */
} UnkRd_020cbe38;

typedef struct UnkCmd_020cbe38 {
    u8 pad0[0x30];
    UnkRd_020cbe38 rd;
} UnkCmd_020cbe38;

typedef struct UnkOut_020cbe38 {
    u8 pad0[0x10];
    u32 f10;             /* 0x010 */
    char name[0x104];    /* 0x014 */
    u32 nameLen;         /* 0x118 */
    u32 attr;            /* 0x11c */
    u8 pad120[0x18];
    u32 t[6];            /* 0x138 */
    u8 pad150[0x18];
    u32 size;            /* 0x168 */
    u32 id;              /* 0x16c */
} UnkOut_020cbe38;

typedef struct UnkSrc_020cbe38 {
    UnkArc_020cbe38 *arc;
    u32 ofs;
} UnkSrc_020cbe38;

typedef struct UnkRange_020cbe38 {
    u32 top;
    u32 bottom;
} UnkRange_020cbe38;

int FSi_TranslateCommand(UnkCmd_020cbe38 *c, u32 cmd, BOOL sync);
void MI_CpuCopy8(const void *src, void *dst, u32 len);
int FSi_ReadTable(UnkSrc_020cbe38 *src, void *dst, u32 len);
BOOL FSi_IsUnreadableRomOffset(UnkArc_020cbe38 *arc, u32 top);

int FSi_RomFatReadDirectory(UnkArc_020cbe38 *arc, UnkCmd_020cbe38 *c, UnkOut_020cbe38 *out) {
    UnkEntry_020cbe38 entry;
    UnkRange_020cbe38 range;
    UnkSrc_020cbe38 src;
    int ret;

    {
        UnkRd_020cbe38 *rd = &c->rd;
        rd->entry = &entry;
        rd->skip = 0;
    }
    ret = FSi_TranslateCommand(c, 3, 1);
    if (ret == 0) {
        out->f10 = 0;
        out->nameLen = entry.nameLen;
        MI_CpuCopy8(entry.name, out->name, out->nameLen);
        out->name[out->nameLen] = 0;
        if (entry.isDir) {
            out->attr = 0x100;
            out->id = entry.ownId | (entry.index << 16);
            out->size = 0;
        } else {
            u32 id;
            UnkFat_020cbe38 *fat;
            out->attr = 0;
            id = *(u32 *)&entry.ownId;
            out->id = id;
            out->size = 0;
            fat = arc->fat;
            if (id * 8 < fat->fatSize) {
                src.arc = arc;
                src.ofs = fat->fatOfs + id * 8;
                if (FSi_ReadTable(&src, &range, 8) == 0) {
                    out->size = range.bottom - range.top;
                    if (FSi_IsUnreadableRomOffset(arc, range.top)) {
                        out->attr |= 0x400;
                    }
                }
            }
        }
        out->t[0] = 0;
        out->t[1] = 0;
        out->t[2] = 0;
        out->t[3] = 0;
        out->t[4] = 0;
        out->t[5] = 0;
    }
    return ret;
}

#pragma thumb reset
