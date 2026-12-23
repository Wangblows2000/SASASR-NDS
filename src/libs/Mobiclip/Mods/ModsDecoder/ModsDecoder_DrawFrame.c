// cc: 2.0/sp2p3
#include <nitro/types.h>

typedef struct {
    u32 a;
    u32 b;
    void *buf0;
    void *buf1;
    u32 c;
    u32 d;
    u32 e;
    u32 f;
    u32 mode;
} Param_02060060;

typedef struct {
    u8 pad0[0x10];
    u32 unk10;
    u32 unk14;
    u8 pad18[0x3c - 0x18];
    void *p3c;
    void *p40;
    u32 unk44;
    u32 unk48;
    u8 pad4c[0x5c - 0x4c];
    u32 *tab5c;
    u32 *tab60;
    u32 *tab64;
    void *buf68;
    void *buf6c;
    u8 pad70[0x9c - 0x70];
    u32 count;
    u32 max;
    u32 wrap;
    u8 pada8[0xc0 - 0xa8];
    u32 idx;
} UnkStruct_02060060;

void *Movie_Alloc(u32 size);
u32 Mods_GetPixelClampTable(void);
void arm_020f9f94(Param_02060060 *p);
void Mods_ConvertYCoCgToRgb555(void *p);

BOOL ModsDecoder_DrawFrame(UnkStruct_02060060 *s, u32 a1, u32 a2, u32 mode)
{
    Param_02060060 prm;

    if (s->count >= s->max) {
        return FALSE;
    }
    if (mode != 0) {
        if (s->buf68 == NULL) {
            s->buf68 = Movie_Alloc(s->unk14 << 8);
            if (s->buf68 == NULL) {
                return FALSE;
            }
        }
        if (s->buf6c == NULL) {
            s->buf6c = Movie_Alloc((s->unk14 >> 1) << 8);
            if (s->buf6c == NULL) {
                return FALSE;
            }
        }
        prm.a = s->tab5c[s->idx];
        prm.b = s->tab60[s->idx];
        prm.buf0 = s->buf68;
        prm.buf1 = s->buf6c;
        prm.c = s->unk10;
        prm.d = s->unk14;
        prm.e = s->tab64[s->idx];
        prm.f = Mods_GetPixelClampTable();
        if (mode == 2) {
            prm.mode = 0;
        } else {
            prm.mode = 1;
        }
        arm_020f9f94(&prm);
        s->p3c = s->buf68;
        s->p40 = s->buf6c;
    } else {
        s->p3c = (void *)s->tab5c[s->idx];
        s->p40 = (void *)s->tab60[s->idx];
    }
    s->unk44 = a1;
    s->unk48 = a2 << 1;
    Mods_ConvertYCoCgToRgb555(&s->p3c);
    s->count++;
    s->idx++;
    if (s->idx == s->wrap) {
        s->idx = 0;
    }
    return TRUE;
}
