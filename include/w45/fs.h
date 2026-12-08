#ifndef W45_FS_H
#define W45_FS_H
#include <nitro/types.h>
#ifdef __cplusplus
extern "C" {
#endif

/* File/archive command object (0x020caXXX-0x020ceXXX module). */
typedef struct W45DirPos {
    void *arc;
    u16 own_id;
    u16 index;
    u32 pos;
} W45DirPos;

typedef struct W45File {
    struct W45File *next;   /* 0x00 */
    void *unk04;            /* 0x04 */
    void *arc;              /* 0x08 */
    u32 stat;               /* 0x0c */
    void *arg;              /* 0x10 */
    s32 error;              /* 0x14 */
    u8 unk18[8];            /* 0x18 */
    W45DirPos dir;          /* 0x20 */
    u32 parent;             /* 0x2c */
    u32 prop[6];            /* 0x30 */
} W45File;

typedef struct W45PathArg {
    u32 id;
    char *path;
    u32 mode;
} W45PathArg;

typedef struct W45Reader {
    void *arc;
    u32 pos;
} W45Reader;

s32 func_020cb77c(W45Reader *r, void *dst, u32 len);
BOOL func_020caae4(W45File *f, u32 cmd, BOOL block);
void *func_020cacc4(const char *path, u32 *id, char *buf);
void func_020cb280(W45File *f);
BOOL func_020cc2e4(W45File *f, u32 *out);
BOOL func_020cc30c(W45File *f, u32 *out);

#ifdef __cplusplus
}
#endif
#endif
