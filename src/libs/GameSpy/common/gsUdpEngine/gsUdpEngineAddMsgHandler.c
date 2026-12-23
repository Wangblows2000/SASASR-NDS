#include <nitro/types.h>
#include "w33/darr.h"

#pragma thumb on

extern char data_0210f4fc[];
extern char data_0210f600[];
extern char data_0210f624[];
extern char data_0210f4dc[];

typedef struct UnkStruct_0209e85c {
    void *sock;         /* 0x00 */
    W33Arr *list4;      /* 0x04 */
    W33Arr *list;       /* 0x08 */
    s32 init;           /* 0x0c */
} UnkStruct_0209e85c;

typedef struct {
    char c[16];
} UnkName_0209e85c;

typedef struct UnkEnt_0209e85c {
    UnkName_0209e85c name;  /* 0x00 */
    UnkName_0209e85c name2; /* 0x10 */
    W33Arr *list20;         /* 0x20 */
    void *cb24;             /* 0x24 */
    void *cb28;             /* 0x28 */
    void *cb2c;             /* 0x2c */
    void *cb30;             /* 0x30 */
    void *cb34;             /* 0x34 */
    void *param38;          /* 0x38 */
} UnkEnt_0209e85c;

UnkStruct_0209e85c *gsUdpEngineGetEngine(void);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

s32 gsUdpEngineAddMsgHandler(const char *name, const char *name2, void *cb34, void *cb2c, void *cb24, void *cb30,
                  void *cb28, void *param) {
    UnkStruct_0209e85c *nn = gsUdpEngineGetEngine();
    UnkEnt_0209e85c e;
    if (nn->init == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f4fc);
        return 3;
    }
    if (name[0] == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f600);
        return 10;
    }
    if (name2[0] == 0) {
        gsDebugFormat(10, 0, 0xf, data_0210f624);
        return 10;
    }
    e.cb2c = cb2c;
    e.cb24 = cb24;
    e.cb34 = cb34;
    e.cb30 = cb30;
    e.cb28 = cb28;
    e.name = *(const UnkName_0209e85c *)name;
    e.name2 = *(const UnkName_0209e85c *)name2;
    e.list20 = ArrayNew(4, 1, NULL);
    if (e.list20 == NULL) {
        gsDebugFormat(10, 2, 1, data_0210f4dc);
        return 1;
    }
    e.param38 = param;
    ArrayAppend(nn->list, &e);
    return 0;
}

#pragma thumb reset
