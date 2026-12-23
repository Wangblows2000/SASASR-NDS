#include <nitro/types.h>
#include "libs/NitroSystem/g2d/g2d_NFT_load.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"
#include "libs/NitroSystem/g2d/g2d_CharCanvas.h"
#include "libs/NitroSystem/g2d/g2d_Load.h"
#include "libs/NitroSystem/g3d/kernel.h"

typedef struct UnkMap_020c583c UnkMap_020c583c;
typedef struct UnkWidth_020c583c UnkWidth_020c583c;

struct UnkWidth_020c583c {
    u32 f0;
    u32 next;
};

struct UnkMap_020c583c {
    u32 f0;
    u32 f4;
    u32 next;
};

static inline BOOL IsSig_020c5724(const NNSG3dResFileHeader *h)
{
    if (h != NULL && h->sigVal == 0x4e465452) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsVer_020c5724(const NNSG3dResFileHeader *h, u16 ver)
{
    if (h != NULL && h->version >= ver) {
        return TRUE;
    }
    return FALSE;
}

static inline BOOL IsValid_020c5724(const NNSG3dResFileHeader *h, u16 ver)
{
    return h != NULL ? (IsSig_020c5724(h) && IsVer_020c5724(h, ver)) : FALSE;
}

#pragma thumb on
BOOL NNSi_G2dGetUnpackedFont(NNSG3dResFileHeader *hdr, UnkFinf_020c5724 **pOut)
{
    BOOL old = FALSE;
    u8 *blk;

    if (!IsValid_020c5724(hdr, 0x102) && !IsValid_020c5724(hdr, 0x101)) {
        if (!IsValid_020c5724(hdr, 0x100)) {
            OS_Terminate();
        }
        old = TRUE;
    }
    NNSi_G2dUnpackNFT(hdr);
    blk = (u8 *)NNS_G2dFindBinaryBlock((NNSG2dBinaryFileHeader *)hdr, 0x46494e46);
    if (blk == NULL) {
        *pOut = NULL;
        return FALSE;
    }
    *pOut = (UnkFinf_020c5724 *)(blk + 8);
    if (old) {
        (*pOut)->glyph->flags = 0;
    }
    return TRUE;
}
#pragma thumb reset

#pragma opt_dead_assignments off
#pragma thumb on

void NNSi_G2dUnpackNFT(NNSG3dResFileHeader *h)
{
    NNSG3dResDictTexData *blk;
    NNSG3dResMdl *info;
    UnkWidth_020c583c *width;
    UnkMap_020c583c *map;
    int i;
    u32 unused = 0;    /* dead store; kept by opt_dead_assignments off, sets the register order */

    blk = (NNSG3dResDictTexData *)((u8 *)h + h->headerSize);
    for (i = 0; i < h->dataBlocks; i++) {
        switch (blk->texImageParam) {
        case 0x46494e46:
            info = (NNSG3dResMdl *)((u8 *)blk + 8);
            info->ofsMat += (u32)h;
            if (info->ofsShp != 0) {
                info->ofsShp += (u32)h;
            }
            if (info->ofsEvpMtx != 0) {
                info->ofsEvpMtx += (u32)h;
            }
            break;
        case 0x43574448:
            width = (UnkWidth_020c583c *)((u8 *)blk + 8);
            if (width->next != 0) {
                width->next += (u32)h;
            }
            break;
        case 0x434d4150:
            map = (UnkMap_020c583c *)((u8 *)blk + 8);
            if (map->next != 0) {
                map->next += (u32)h;
            }
            break;
        case 0x43474c50:
            break;
        }
        blk = (NNSG3dResDictTexData *)((u8 *)blk + blk->extraParam);
    }
}

#pragma thumb reset
#pragma opt_dead_assignments reset

