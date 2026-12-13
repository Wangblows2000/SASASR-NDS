#include <nitro/types.h>

typedef struct {
    u32 sig;
    u16 bom;
    u16 version;
} UnkHdr_020c5724;

typedef struct {
    u8 pad[7];
    u8 f7;
} UnkGlyph_020c5724;

typedef struct {
    u8 pad[8];
    UnkGlyph_020c5724 *glyph;
} UnkFinf_020c5724;

void func_020d86f4(void);
void func_020c583c(UnkHdr_020c5724 *hdr);
void *func_020c1360(UnkHdr_020c5724 *hdr, u32 kind);

static inline BOOL IsSig_020c5724(const UnkHdr_020c5724 *h)
{
    if (h != NULL && h->sig == 0x4e465452) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsVer_020c5724(const UnkHdr_020c5724 *h, u16 ver)
{
    if (h != NULL && h->version >= ver) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsValid_020c5724(const UnkHdr_020c5724 *h, u16 ver)
{
    return h != NULL ? (IsSig_020c5724(h) && IsVer_020c5724(h, ver)) : FALSE;
}

#pragma thumb on
BOOL func_020c5724(UnkHdr_020c5724 *hdr, UnkFinf_020c5724 **pOut)
{
    BOOL old = FALSE;
    u8 *blk;

    if (!IsValid_020c5724(hdr, 0x102) && !IsValid_020c5724(hdr, 0x101)) {
        if (!IsValid_020c5724(hdr, 0x100)) {
            func_020d86f4();
        }
        old = TRUE;
    }
    func_020c583c(hdr);
    blk = func_020c1360(hdr, 0x46494e46);
    if (blk == NULL) {
        *pOut = NULL;
        return FALSE;
    }
    *pOut = (UnkFinf_020c5724 *)(blk + 8);
    if (old) {
        (*pOut)->glyph->f7 = 0;
    }
    return TRUE;
}
#pragma thumb reset
