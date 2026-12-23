#ifndef LIBS_GAMESPY_GP_GPIKEYS_H
#define LIBS_GAMESPY_GP_GPIKEYS_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/gp/gpiBuddy.h"

typedef struct GPIKey GPIKey;
typedef struct W97Buf W97Buf;
typedef struct W97Conn_gpiSaveKeysToBuffer W97Conn_gpiSaveKeysToBuffer;

struct GPIKey {
    /* 000 */ char *keyName;
    /* 004 */ char *keyValue;
};

/* connection object: *(W97Conn **)conn */
struct W97Conn_gpiSaveKeysToBuffer {
    u8 pad0[0x1f0];
    s32 sock;           /* 0x1f0 */
    s32 connectState;   /* 0x1f4 */
    W97Buf sockBuf;     /* 0x1f8 */
    char *input;        /* 0x208 */
    s32 inputSize;      /* 0x20c */
    W97Buf outBuf;      /* 0x210 */
    u8 pad220[0x610 - 0x220];
    char ticket[0x20];  /* 0x610 */
    u32 kaTime;         /* 0x630 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_02110bf4[];
extern char data_02110c04[];
extern char data_02110c18[];
extern char data_02110c2c[];
extern char data_02110c38[];
extern char data_02110c64[];

void gpiStatusInfoKeyFree(u8 *p0);
s32 gpiStatusInfoKeysInit(u8 *p0);
void gpiStatusInfoKeysDestroy(u8 *p0);
void gpiStatusInfoKeyCompFunc(u8 *p0, u8 *p1);
int gpiStatusInfoAddKey(void *p, void *a1, const char *k, const char *v);
int gpiStatusInfoSetKey(void *p, void *dict, const char *key, const char *val);
int gpiStatusInfoCheckKey(void *p, void *dict, const char *key, char **out);
s32 gpiSaveKeysToBuffer(W97Conn_gpiSaveKeysToBuffer **conn, char **out);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPIKEYS_H */
