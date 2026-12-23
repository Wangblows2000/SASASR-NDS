#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020a368c {
    u8 pad0[0x108];
    s32 busy;           /* 0x108 */
    u8 pad10C[0x198 - 0x10c];
    s32 unk198;         /* 0x198 */
    u8 pad19C[0x1f4 - 0x19c];
    s32 state;          /* 0x1f4 */
    u8 pad1F8[0x210 - 0x1f8];
    u8 out[0x2c];       /* 0x210 */
    u32 id;             /* 0x23c */
    u8 pad240[0x3b8 - 0x240];
    char name[0x100];   /* 0x3b8 */
    char pass[0x100];   /* 0x4b8 */
} UnkStruct_020a368c;

extern const char data_0210ff5c[];
extern const char data_0210fff8[];
extern const char data_02110010[];
extern const char data_02110028[];
extern const char data_0210ffa8[];
extern const char data_02110034[];
extern const char data_02110044[];
extern const char data_0210ffd0[];

void gpiSetErrorString(UnkStruct_020a368c **c, const char *msg);
void strzcpy(char *dst, const char *src, u32 n);
s32 strcmp(const char *a, const char *b);
s32 gpiAppendStringToBuffer(UnkStruct_020a368c **c, void *b, const char *s);
s32 gpiAppendIntToBuffer(UnkStruct_020a368c **c, void *b, u32 v);

s32 gpSetStatusA(UnkStruct_020a368c **conn, u32 id, const char *name, const char *pass) {
    char nameBuf[0x100];
    char passBuf[0x100];
    UnkStruct_020a368c *g;
    s32 i;

    if (conn == NULL || (g = *conn) == NULL) {
        return 2;
    }
    if (g->busy != 0) {
        return 0;
    }
    if (g->state == 4) {
        gpiSetErrorString(conn, data_0210ff5c);
        return 2;
    }
    if (name == NULL) {
        gpiSetErrorString(conn, data_0210fff8);
        return 2;
    }
    if (pass == NULL) {
        gpiSetErrorString(conn, data_02110010);
        return 2;
    }
    strzcpy(nameBuf, name, 0x100);
    for (i = 0; nameBuf[i] != 0; i++) {
        if (nameBuf[i] == '\\') {
            nameBuf[i] = '/';
        }
    }
    strzcpy(passBuf, pass, 0x100);
    for (i = 0; passBuf[i] != 0; i++) {
        if (passBuf[i] == '\\') {
            passBuf[i] = '/';
        }
    }
    if (id == g->id && strcmp(nameBuf, g->name) == 0 && strcmp(passBuf, g->pass) == 0) {
        return 0;
    }
    g->id = id;
    strzcpy(g->name, nameBuf, 0x100);
    strzcpy(g->pass, passBuf, 0x100);
    gpiAppendStringToBuffer(conn, g->out, data_02110028);
    gpiAppendIntToBuffer(conn, g->out, id);
    gpiAppendStringToBuffer(conn, g->out, data_0210ffa8);
    gpiAppendIntToBuffer(conn, g->out, g->unk198);
    gpiAppendStringToBuffer(conn, g->out, data_02110034);
    gpiAppendStringToBuffer(conn, g->out, nameBuf);
    gpiAppendStringToBuffer(conn, g->out, data_02110044);
    gpiAppendStringToBuffer(conn, g->out, passBuf);
    gpiAppendStringToBuffer(conn, g->out, data_0210ffd0);
    return 0;
}

#pragma thumb reset
