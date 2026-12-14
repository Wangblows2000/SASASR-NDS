#include <nitro/types.h>
#include <w44/resdict.h>

typedef struct {
    u16 ofs;
    u8 num;
    u8 flag;
} UnkIdx_020c5abc;

typedef struct {
    u16 ofsTexDict;
    u16 unk2;
    W44ResDict dict;
} UnkMatSet_020c5abc;

typedef struct {
    u8 pad0[0x14];
    u32 texImageParam;
    u8 pad18[8];
    u16 origW;
    u16 origH;
    fx32 magW;
    fx32 magH;
} UnkMat_020c5abc;

typedef struct {
    u8 pad0[8];
    u32 texKey;
    u8 padc[0xc];
    u32 tex4x4Key;
} UnkTex_020c5abc;

typedef struct {
    u32 param;
    u32 size;
} UnkTexData_020c5abc;

fx32 func_020cd8e8(fx32 a, fx32 b);

static inline UnkMat_020c5abc *GetMat_020c5abc(UnkMatSet_020c5abc *ms, u32 idx)
{
    if (ms != NULL) {
        u32 *p = (u32 *)W44_DictByIdx(&ms->dict, idx);
        if (p != NULL) {
            return (UnkMat_020c5abc *)((u8 *)ms + *p);
        }
    }
    return NULL;
}

#pragma thumb on
void func_020c5abc(UnkMatSet_020c5abc *ms, UnkIdx_020c5abc *e, UnkTex_020c5abc *tex, UnkTexData_020c5abc *data)
{
    u8 *list;
    u32 h;
    u32 ofs;
    u32 key;
    u32 i;

    list = (u8 *)ms + e->ofs;

    if ((data->param & 0x1c000000) != 0x14000000) {
        ofs = (u16)tex->texKey & 0x1fffffff;
    } else {
        ofs = (u16)tex->tex4x4Key & 0x1fffffff;
    }

    for (i = 0; i < e->num; i++) {
        UnkMat_020c5abc *mat = GetMat_020c5abc(ms, list[i]);
        u32 w;
        mat->texImageParam |= data->param + ofs;
        w = data->size & 0x7ff;
        h = (data->size & (0x7ff << 11)) >> 11;
        if (w != mat->origW) {
            mat->magW = func_020cd8e8(w << 12, mat->origW << 12);
        } else {
            mat->magW = 0x1000;
        }
        if (h != mat->origH) {
            mat->magH = func_020cd8e8(h << 12, mat->origH << 12);
        } else {
            mat->magH = 0x1000;
        }
    }
    e->flag |= 1;
}
#pragma thumb reset
