#ifndef GAME_MENU_SCRIPTSCENE_H
#define GAME_MENU_SCRIPTSCENE_H

#include <nitro/types.h>
#include "base.h"

typedef struct UnkArgs_0204c5f0 UnkArgs_0204c5f0;
typedef struct UnkArgs_0204c610 UnkArgs_0204c610;
typedef struct UnkArgs_0204c638 UnkArgs_0204c638;
typedef struct UnkArgs_0204c660 UnkArgs_0204c660;
typedef struct UnkArgs_0204c688 UnkArgs_0204c688;
typedef struct UnkArgs_0204c6b4 UnkArgs_0204c6b4;
typedef struct UnkArgs_0204c6e0 UnkArgs_0204c6e0;
typedef struct UnkArgs_0204c700 UnkArgs_0204c700;
typedef struct UnkArgs_0204c7e8 UnkArgs_0204c7e8;
typedef struct UnkArgs_0204c8ec UnkArgs_0204c8ec;
typedef struct UnkArgs_0204c9c8 UnkArgs_0204c9c8;
typedef struct UnkArgs_0204ca38 UnkArgs_0204ca38;
typedef struct UnkArgs_0204cb3c UnkArgs_0204cb3c;
typedef struct UnkMsg_0204c5f0 UnkMsg_0204c5f0;
typedef struct UnkMsg_0204c610 UnkMsg_0204c610;
typedef struct UnkMsg_0204c638 UnkMsg_0204c638;
typedef struct UnkMsg_0204c660 UnkMsg_0204c660;
typedef struct UnkMsg_0204c688 UnkMsg_0204c688;
typedef struct UnkMsg_0204c6b4 UnkMsg_0204c6b4;
typedef struct UnkMsg_0204c6e0 UnkMsg_0204c6e0;
typedef struct UnkMsg_0204c9c8 UnkMsg_0204c9c8;
typedef struct UnkReq_0204c700 UnkReq_0204c700;
typedef struct UnkReq_0204c7e8 UnkReq_0204c7e8;
typedef struct UnkReq_0204c8ec UnkReq_0204c8ec;
typedef struct UnkReq_0204ca38 UnkReq_0204ca38;
typedef struct UnkReq_0204cb3c UnkReq_0204cb3c;

struct UnkArgs_0204c610 { const char *f0; s32 f4; };

struct UnkMsg_0204c610 { u8 pad[0xc]; UnkArgs_0204c610 *fc; };

struct UnkArgs_0204ca38 {
    float x;
    float y;
    float z;
    float w;
};

struct UnkReq_0204ca38 {
    u8 pad0[0xc];
    UnkArgs_0204ca38 *args;
    s32 argc;
};

struct UnkArgs_0204cb3c {
    float x;
    float y;
    float z;
    float w;
};

struct UnkReq_0204cb3c {
    u8 pad0[0xc];
    UnkArgs_0204cb3c *args;
    s32 argc;
};

struct UnkArgs_0204c8ec {
    const char *name;
    float x;
    float y;
    float z;
    u32 n;
};

struct UnkReq_0204c8ec {
    u8 pad0[0xc];
    UnkArgs_0204c8ec *args;
    s32 argc;
};

struct UnkArgs_0204c700 {
    const char *name;
    float x;
    float y;
    float z;
    u32 n;
};

struct UnkReq_0204c700 {
    u8 pad0[0xc];
    UnkArgs_0204c700 *args;
    s32 argc;
};

struct UnkArgs_0204c6b4 { const char *f0; s32 f4; };

struct UnkMsg_0204c6b4 { u8 pad[0xc]; UnkArgs_0204c6b4 *fc; };

struct UnkArgs_0204c688 { const char *f0; s32 f4; };

struct UnkMsg_0204c688 { u8 pad[0xc]; UnkArgs_0204c688 *fc; };

struct UnkArgs_0204c6e0 { const char *f0; };

struct UnkMsg_0204c6e0 { u8 pad[0xc]; UnkArgs_0204c6e0 *fc; };

struct UnkArgs_0204c5f0 { const char *f0; };

struct UnkMsg_0204c5f0 { u8 pad[0xc]; UnkArgs_0204c5f0 *fc; };

struct UnkArgs_0204c7e8 {
    const char *name;
    float x;
    float y;
    float z;
    u32 n;
};

struct UnkReq_0204c7e8 {
    u8 pad0[0xc];
    UnkArgs_0204c7e8 *args;
    s32 argc;
};

struct UnkArgs_0204c9c8 { const char *f0; float f4; s32 f8; };

struct UnkMsg_0204c9c8 { u8 pad[0xc]; UnkArgs_0204c9c8 *fc; };

struct UnkArgs_0204c660 { const char *f0; s32 f4; };

struct UnkMsg_0204c660 { u8 pad[0xc]; UnkArgs_0204c660 *fc; };

struct UnkArgs_0204c638 { const char *f0; s32 f4; };

struct UnkMsg_0204c638 { u8 pad[0xc]; UnkArgs_0204c638 *fc; };

#ifdef __cplusplus
extern "C" {
#endif

void ScriptScene_RemoveAllModels(void);
void ScriptScene_AddModel(s32 p0, u8 *p1);
void ScriptScene_RemoveModel(void *o, UnkMsg_0204c5f0 *m);
void ScriptScene_LoadAnim(void *o, UnkMsg_0204c610 *m);
void ScriptScene_UnloadAnim(void *o, UnkMsg_0204c638 *m);
void ScriptScene_SetDefaultAnim(void *o, UnkMsg_0204c660 *m);
void ScriptScene_PlayAnimOnce(void *o, UnkMsg_0204c688 *m);
void ScriptScene_PlayAnimLooped(void *o, UnkMsg_0204c6b4 *m);
void ScriptScene_PlayDefaultAnim(void *o, UnkMsg_0204c6e0 *m);
void ScriptScene_MoveModelTo(void *self, UnkReq_0204c700 *req);
void ScriptScene_RotateModelTo(void *self, UnkReq_0204c7e8 *req);
void ScriptScene_MoveModelBy(void *self, UnkReq_0204c8ec *req);
void ScriptScene_RotateModelYBy(void *o, UnkMsg_0204c9c8 *m);
void ScriptScene_MoveCamera(void *self, UnkReq_0204ca38 *req);
void ScriptScene_MoveCameraTarget(void *self, UnkReq_0204cb3c *req);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MENU_SCRIPTSCENE_H */
