#include <nitro/types.h>

typedef struct {
    s32 a;
    s32 b;
} Path_0200551c;

typedef struct {
    u8 data[0x48];
} File_0200551c;

typedef struct {
    u8 data[0x14];
} Ctx_0200551c;

typedef struct {
    s32 len;
    u8 pad4[8];
    union {
        u8 *buf;
        u8 flag;
    } u;
    Path_0200551c path;
    s32 pos;
} Obj_0200551c;

typedef struct {
    u8 f0;
    u8 f1;
} Cfg_0200551c;

extern Cfg_0200551c sFileSystem;

void MI_CpuCopy8(const void *, void *, u32);
void MI_InitUncompContextLZ(Ctx_0200551c *, void *, const void *);
s32 MI_ReadUncompLZ8(Ctx_0200551c *, const void *, s32);
void OS_Terminate(void);
void FS_InitFile(File_0200551c *);
BOOL FS_OpenFileFast(File_0200551c *, Path_0200551c);
s32 FS_ReadFile(File_0200551c *, void *, s32);
void FS_CloseFile(File_0200551c *);

#pragma thumb on

s32 FileReader_ReadCompressed(Obj_0200551c *o, void *dst, s32 n)
{
    File_0200551c f;
    Ctx_0200551c cm;
    Ctx_0200551c cf;
    u8 buf[0x40];
    u32 hm;
    u32 hf;
    s32 k;

    if (n <= 0 || dst == NULL) {
        return -(n != 0);
    }
    if (sFileSystem.f1) {
        if (o->u.buf == NULL) {
            return -1;
        }
        MI_CpuCopy8(o->u.buf, &hm, 4);
        o->pos += 4;
        MI_InitUncompContextLZ(&cm, dst, &hm);
        for (;;) {
            k = 0x40;
            if (o->len - o->pos < 0x40) {
                k = o->len - o->pos;
            }
            if (k <= 0) {
                OS_Terminate();
            }
            if (MI_ReadUncompLZ8(&cm, o->u.buf + o->pos, k) == 0) {
                o->pos += k;
                break;
            }
            o->pos += k;
        }
        return hm >> 8;
    } else {
        if (o->u.flag == 0) {
            return -1;
        }
        FS_InitFile(&f);
        FS_OpenFileFast(&f, o->path);
        FS_ReadFile(&f, &hf, 4);
        MI_InitUncompContextLZ(&cf, dst, &hf);
        do {
            k = FS_ReadFile(&f, buf, 0x40);
            if (k <= 0) {
                OS_Terminate();
            }
        } while (MI_ReadUncompLZ8(&cf, buf, k) != 0);
        FS_CloseFile(&f);
        return hf >> 8;
    }
}

#pragma thumb reset
