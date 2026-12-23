// cc: 2.0/sp2p3
// flags: -O4,p -proc arm946e -enum int -char signed -gccext,on -fp soft -interworking -sym on -gccinc -nolink -msgstyle gcc -w off -lang c++ -Cpp_exceptions off
#include <nitro/types.h>

struct UnkStream_0205f710 {
    virtual void v0();
    virtual void v1();
    virtual BOOL Seek(u32 pos);
    virtual BOOL Read(void *buf, u32 size);
    u32 f4;
    u32 pos;
    int k;
    int m;
    u32 pos2;
};

struct UnkAud_0205f710 {
    u8 pad0[0x1cc];
    u32 f1cc;
    u8 pad1d0[0x8c0 - 0x1d0];
    u8 f8c0[0xc34];
    u32 f14f4;
};

struct UnkDec_0205f710 {
    u8 pad0[4];
    u32 f4;
    u32 f8;
    u8 padc[0x3c - 0xc];
    void *f3c;
    void *f40;
    void *f44;
};

struct UnkStruct_0205f710 {
    UnkStream_0205f710 *f0;
    char magic[6];      /* 0x04 */
    u16 version;        /* 0x0a */
    u8 padc[4];
    u32 f10;
    u32 f14;
    u8 pad18[4];
    u16 f1c;
    u16 f1e;
    u8 pad20[4];
    u32 f24;
    u32 f28;
    u32 f2c;
    u32 f30;
    UnkDec_0205f710 *f34;
    void *f38;
    u8 pad3c[0x4c - 0x3c];
    u32 f4c;
    u32 f50;
    void *f54;
    UnkAud_0205f710 *f58;
    void **f5c;
    void **f60;
    void *f64;
    u8 pad68[0x70 - 0x68];
    void *f70[2];
    u32 f78;
    u8 pad7c[4];
    u32 f80;
    u8 pad84[4];
    u32 f88;
    u8 pad8c[4];
    u32 f90;
    void *f94;
    u32 f98;
    u32 f9c;
    u32 fa0;
    u32 fa4;
    u32 fa8[6];
    u32 fc0;
    u8 padc4[0xd0 - 0xc4];
    u32 fd0;
};

extern "C" {

extern u8 kModsCoeffTableB[];

void *Movie_Alloc(u32 size);
void MIi_CpuClearFast(u32 v, void *dst, u32 size);
void MI_CpuFill8(void *dst, u32 v, u32 size);
void *Mods_GetFrameDecoderCode(void);
void *Mods_GetCoeffTable(void);
u8 *Mods_GetPixelClampTable(void);
void *Mods_GetRgb5ClampTable(void);

BOOL ModsDecoder_Init(UnkStruct_0205f710 *p, UnkStream_0205f710 *s, u32 n) {
    u32 word;
    char tag[2];
    u16 len;
    u32 i;
    s32 j;
    u32 pos;
    int k;
    int m;
    u32 pos2;

    p->f0 = s;
    p->fd0 = s->pos;
    if (!p->f0->Read(p->magic, 0x30))
        return FALSE;
    if (p->magic[0] != 'M' || p->magic[1] != 'O' || p->magic[2] != 'D' || p->magic[3] != 'S' ||
        p->magic[4] != 'N' || (p->magic[5] != '2' && p->magic[5] != '3') || p->version != 10)
        return FALSE;
    if (p->magic[4] == 'N' && p->magic[5] == '3') {
        do {
            if (!p->f0->Read(tag, 2))
                return FALSE;
            if (!p->f0->Read(&len, 2))
                return FALSE;
            if (!p->f0->Seek((len << 2) + p->f0->pos))
                return FALSE;
        } while (tag[0] != 'H' || tag[1] != 'E');
    }
    if (p->f1c != 0 && p->f1c != 1 && p->f1c != 2)
        return FALSE;
    p->f34 = (UnkDec_0205f710 *)Movie_Alloc(0x454);
    MIi_CpuClearFast(0, p->f34, 0x454);
    p->f38 = Mods_GetFrameDecoderCode();
    p->f34->f3c = Mods_GetCoeffTable();
    p->f34->f40 = kModsCoeffTableB;
    p->f34->f44 = Mods_GetPixelClampTable() + 0x40;
    p->f4c = p->f10;
    p->f50 = p->f14;
    p->f54 = Mods_GetRgb5ClampTable();
    p->f34->f4 = p->f10;
    p->f34->f8 = p->f14;
    if (p->f10 > 0x100)
        return FALSE;
    if (n < 6)
        return FALSE;
    p->fa4 = n;
    p->f5c = (void **)Movie_Alloc(n * 4);
    if (p->f5c == NULL)
        return FALSE;
    p->f60 = (void **)Movie_Alloc(p->fa4 * 4);
    if (p->f60 == NULL)
        return FALSE;
    for (i = 0; i < p->fa4; i++) {
        p->f5c[i] = Movie_Alloc(p->f14 << 8);
        if (p->f5c[i] == NULL)
            return FALSE;
        p->f60[i] = Movie_Alloc((p->f14 >> 1) << 8);
        if (p->f60[i] == NULL)
            return FALSE;
        MIi_CpuClearFast(0, p->f5c[i], p->f14 << 8);
        MI_CpuFill8(p->f60[i], 0x80, (p->f14 >> 1) << 8);
    }
    p->f64 = Movie_Alloc(p->fa4 * 4);
    if (p->f64 == NULL)
        return FALSE;
    p->f98 = 0;
    p->fa8[0] = 0;
    for (j = 1; j < 6; j++)
        p->fa8[j] = p->fa4 - j;
    p->fc0 = 0;
    p->fa0 = 0;
    p->f9c = 0;
    for (j = 0; j < 2; j++) {
        p->f70[j] = Movie_Alloc(p->f24 + 0x400);
        if (p->f70[j] == NULL)
            return FALSE;
    }
    if (p->f1c != 0) {
        p->f58 = (UnkAud_0205f710 *)Movie_Alloc(p->f1e * sizeof(UnkAud_0205f710));
        if (p->f58 == NULL)
            return FALSE;
        MIi_CpuClearFast(0, p->f58, p->f1e * sizeof(UnkAud_0205f710));
    }
    pos = p->f0->pos;
    p->f0->Seek(p->f2c + p->fd0);
    p->f94 = Movie_Alloc(p->f30 << 3);
    if (!p->f0->Read(p->f94, p->f30 << 3))
        return FALSE;
    p->f0->Seek(pos);
    if (p->f1c == 1) {
        pos2 = p->f0->pos;
        p->f0->Seek(p->f28 + p->fd0);
        for (k = 0; k < p->f1e; k++) {
            if (!p->f0->Read(p->f58[k].f8c0, 0xc34))
                return FALSE;
            p->f58[k].f14f4 = 2;
        }
        p->f0->Seek(pos2);
    } else if (p->f1c == 2) {
        for (m = 0; m < p->f1e; m++)
            p->f58[m].f1cc = 2;
    }
    p->f0->Read(&word, 4);
    p->f78 = word >> 14;
    p->f88 = word & 0x3fff;
    p->f80 = 0;
    p->f0->Read(p->f70[0], p->f78 + 4);
    p->f90 = 1;
    return TRUE;
}

}
