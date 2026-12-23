#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x14];
    char *url;              /* 0x14 */
    u8 pad18[0x190 - 0x18];
    s32 unk190;             /* 0x190 */
    s32 mode;               /* 0x194 */
    s32 unk198;             /* 0x198 */
    s32 unk19C;             /* 0x19c */
    void *fn1A0;            /* 0x1a0 */
    void *fn1A4;            /* 0x1a4 */
    void *fn1A8;            /* 0x1a8 */
    void *fn1AC;            /* 0x1ac */
} UnkReq_0209f7a0;

extern char data_0210f78c[];

UnkReq_0209f7a0 *ghiRequestToConnection(s32 id);
s32 strncmp(const char *a, const char *b, u32 n);
void ghiEncryptorSslInitFunc(void);
void ghiEncryptorSslCleanupFunc(void);
void ghiEncryptorSslEncryptFunc(void);
void ghiEncryptorSslDecryptFunc(void);

BOOL ghttpSetRequestEncryptionEngine(s32 id, s32 mode) {
    UnkReq_0209f7a0 *r = ghiRequestToConnection(id);
    if (r == 0) {
        return FALSE;
    }
    if (r->mode == mode) {
        return TRUE;
    }
    if (r->unk190 != 0 && r->mode != mode) {
        return FALSE;
    }
    if (mode == 0 && strncmp(r->url, data_0210f78c, 8) == 0) {
        return FALSE;
    }
    r->mode = mode;
    if (mode == 0) {
        r->unk190 = 0;
        return TRUE;
    }
    r->unk190 = 0;
    r->fn1A0 = ghiEncryptorSslInitFunc;
    r->fn1A4 = ghiEncryptorSslCleanupFunc;
    r->fn1A8 = ghiEncryptorSslEncryptFunc;
    r->fn1AC = ghiEncryptorSslDecryptFunc;
    r->unk198 = 0;
    r->unk19C = 0;
    return TRUE;
}

#pragma thumb reset
