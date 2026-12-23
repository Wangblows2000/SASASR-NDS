#ifndef LIBS_GAMESPY_COMMON_GSAVAILABLE_H
#define LIBS_GAMESPY_COMMON_GSAVAILABLE_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/types.h"

typedef struct GSIACState GSIACState;
typedef struct SOCKADDR_IN SOCKADDR_IN;


#ifdef __cplusplus
extern "C" {
#endif

extern char data_0210f1a0[];
extern char data_0210f1c4[];
extern s32 __GSIACResult;
extern char __GSIACGamename[];
extern char GSIACHostname[];
extern GSIACState sAC_gsAvailable;
extern SOCKADDR_IN data_02120ee8;
extern u32 data_02120eec;
extern u8 data_02120ef0[];
extern char data_02120ef5[];

BOOL get_sockaddrin(const char *host, s32 port0, SOCKADDR_IN *sa);
void SendPacket_gsAvailable(void);
void GSIStartAvailableCheck(const char *gamename);
s32 HandlePacket_gsAvailable(const char *buf, s32 len, SOCKADDR_IN *from, u32 *result);
s32 GSIAvailableCheckThink(void);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_COMMON_GSAVAILABLE_H */
