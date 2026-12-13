#include <nitro/types.h>

typedef struct {
    u8 pad[0x20];
    u16 flags;
} UnkTex_020c61c8;

extern u32 (*data_0211399c)(u32 size, BOOL is4x4, BOOL transient);
extern u32 (*data_021139a4)(u32 size, BOOL is4pltt, BOOL transient);
extern void (*data_021139a0)(u32 key);
extern void (*data_021139a8)(u32 key);

UnkTex_020c61c8 *func_020c652c(u32 *res);
void *func_020c6524(u32 *res);
u32 func_020c5988(UnkTex_020c61c8 *tex);
u32 func_020c5998(UnkTex_020c61c8 *tex);
u32 func_020c5a64(UnkTex_020c61c8 *tex);
void func_020c59a8(UnkTex_020c61c8 *tex, u32 key, u32 key4x4);
void func_020c5a74(UnkTex_020c61c8 *tex, u32 key);
void func_020c59b8(UnkTex_020c61c8 *tex, BOOL b);
void func_020c5a78(UnkTex_020c61c8 *tex, BOOL b);
void func_020c5e68(void *mdl, UnkTex_020c61c8 *tex);

#pragma thumb on
BOOL func_020c61c8(u32 *res)
{
    u32 sz4x4;
    u32 szPltt;
    BOOL texOk;
    u32 keyTex;
    u32 key4x4;
    BOOL ok4x4;
    UnkTex_020c61c8 *tex;
    BOOL plttOk;
    u32 szTex;
    u32 keyPltt;

    switch (*res) {
    case 0x30444d42:
    case 0x30585442:
        texOk = TRUE;
        ok4x4 = TRUE;
        plttOk = TRUE;
        tex = func_020c652c(res);
        if (tex != NULL) {
            szTex = func_020c5988(tex);
            sz4x4 = func_020c5998(tex);
            szPltt = func_020c5a64(tex);
            if (szTex != 0) {
                keyTex = (*data_0211399c)(szTex, FALSE, FALSE);
                if (keyTex == 0) {
                    texOk = FALSE;
                }
            } else {
                keyTex = 0;
            }
            if (sz4x4 != 0) {
                key4x4 = (*data_0211399c)(sz4x4, TRUE, FALSE);
                if (key4x4 == 0) {
                    ok4x4 = FALSE;
                }
            } else {
                key4x4 = 0;
            }
            if (szPltt != 0) {
                keyPltt = (*data_021139a4)(szPltt, tex->flags & 0x8000, FALSE);
                if (keyPltt == 0) {
                    plttOk = FALSE;
                }
            } else {
                keyPltt = 0;
            }
            if (!texOk || !ok4x4 || !plttOk) {
                if (plttOk) {
                    (*data_021139a8)(keyPltt);
                }
                if (ok4x4) {
                    (*data_021139a0)(key4x4);
                }
                if (texOk) {
                    (*data_021139a0)(keyTex);
                }
                return FALSE;
            }
            func_020c59a8(tex, keyTex, key4x4);
            func_020c5a74(tex, keyPltt);
            func_020c59b8(tex, TRUE);
            func_020c5a78(tex, TRUE);
        }
        if (*res == 0x30444d42) {
            void *mdl = func_020c6524(res);
            if (tex != NULL) {
                func_020c5e68(mdl, tex);
            }
        }
        return TRUE;
    case 0x30414342:
    case 0x30414d42:
    case 0x30415442:
    case 0x30415642:
    case 0x30505442:
        return TRUE;
    default:
        return FALSE;
    }
}
#pragma thumb reset
