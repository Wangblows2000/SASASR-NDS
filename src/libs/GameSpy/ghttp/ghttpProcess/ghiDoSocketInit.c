#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[4];
    s32 id;                 /* 0x04 */
    u8 pad8[0x10 - 8];
    s32 state;              /* 0x10 */
    u8 pad14[0x28 - 0x14];
    s32 secure;             /* 0x28 */
    u8 pad2C[0x3c - 0x2c];
    s32 err;                /* 0x3c */
    u8 pad40[0x120 - 0x40];
    s32 failed;             /* 0x120 */
    u8 pad124[0x194 - 0x124];
    s32 encMode;            /* 0x194 */
} UnkConn_020a1f80;

extern char data_0210fc34[];
extern char data_0210fc4c[];
extern char data_0210fc94[];

void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);
void ghiCallProgressCallback(UnkConn_020a1f80 *c, s32 a, s32 b);
void SocketStartUp(void);
BOOL ghiParseURL(UnkConn_020a1f80 *c);
BOOL ghttpSetRequestEncryptionEngine(s32 id, s32 mode);

void ghiDoSocketInit(UnkConn_020a1f80 *c) {
    gsDebugFormat(8, 3, 0x10, data_0210fc34);
    ghiCallProgressCallback(c, 0, 0);
    SocketStartUp();
    if (!ghiParseURL(c)) {
        c->failed = 1;
        c->err = 3;
        return;
    }
    if (c->secure == 1 && c->encMode == 0) {
        ghttpSetRequestEncryptionEngine(c->id, 1);
        gsDebugFormat(8, 0, 2, data_0210fc4c);
    } else if (c->secure != 1 && c->encMode != 0) {
        ghttpSetRequestEncryptionEngine(c->id, 0);
        gsDebugFormat(8, 0, 2, data_0210fc94);
    }
    c->state = 1;
    ghiCallProgressCallback(c, 0, 0);
}

#pragma thumb reset
