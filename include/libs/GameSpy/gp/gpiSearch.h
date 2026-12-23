#ifndef LIBS_GAMESPY_GP_GPISEARCH_H
#define LIBS_GAMESPY_GP_GPISEARCH_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/gp/gpiBuffer.h"
#include "libs/GameSpy/gp/gpiConnect.h"
#include "libs/GameSpy/types.h"

typedef struct Conn_020aa2f4 Conn_020aa2f4;
typedef struct GPIBuffer GPIBuffer;
typedef struct GPIOperation GPIOperation;
typedef struct GPISearchData GPISearchData;

typedef enum GPISearchType {
    GPI_SEARCH_PROFILES = 1,
    GPI_SEARCH_ISVALID = 2,
    GPI_SEARCH_NICKS = 3,
    GPI_SEARCH_PLAYERS = 4,
    GPI_SEARCH_CHECK = 5,
    GPI_SEARCH_NEWUSER = 6,
    GPI_SEARCH_OTHERS = 7,
    GPI_SEARCH_SUGGEST_UNIQUE = 8,
    GPI_SEARCH_OTHERS_LIST = 9
} GPISearchType;

struct GPISearchData {
    /* 000 */ int type;  /* GPISearchType */
    /* 004 */ SOCKET sock;
    /* 008 */ GPIBuffer inputBuffer;  /* starts with 0x1000 bytes */
    /* 018 */ GPIBuffer outputBuffer;
    /* 028 */ char nick [31];
    /* 047 */ char uniquenick [21];  /* also the preferred nick of type 8 */
    /* 05c */ char email [51];
    /* 08f */ char firstname [31];
    /* 0ae */ char lastname [31];
    /* 0cd */ char password [31];
    /* 0ec */ char cdkey [65];
    /* 12d */ u8 pad_12d[0x3];
    /* 130 */ s32 unk_130;  /* not used here */
    /* 134 */ int icquin;
    /* 138 */ int skip;  /* number of matches to skip */
    /* 13c */ int productID;  /* 13c for type 4 */
    /* 140 */ GPIBool processing;  /* guards against nested processing */
    /* 144 */ GPIBool remove;  /* gpiProcessSearches removes the operation */
    /* 148 */ u32 searchStartTime;  /* ms */
    /* 14c */ int *revBuddyProfileIds;  /* type 9 */
    /* 150 */ int numOfRevBuddyProfiles;  /* type 9 */
};

struct Conn_020aa2f4 {
    u8 pad0[0x198];
    s32 f198;
    s32 f19c;
    s32 f1a0;
    s32 f1a4;
    u8 pad1a8[0x5b8 - 0x1a8];
    s32 f5b8;
    u8 pad5bc[0x608 - 0x5bc];
    s32 f608;
    s32 f60c;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char GPSearchManagerHostname[];
extern char data_021110dc[];
extern char data_021110ec[];
extern char data_02111114[];
extern char data_02111148[];
extern char data_02111178[];
extern char data_021111a0[];
extern char data_021111b4[];
extern char data_021111cc[];
extern char data_021111d0[];
extern char data_021111fc[];
extern char data_02111208[];
extern char data_02111214[];
extern char data_02111220[];
extern char data_02111230[];
extern char data_0211123c[];
extern char data_02111244[];
extern char data_02111254[];
extern char data_0211125c[];
extern char data_02111268[];
extern char data_02111274[];
extern char data_02111280[];
extern char data_02111288[];
extern char data_02111290[];
extern char data_02111298[];
extern char data_021112a4[];
extern char data_021112b0[];
extern char data_021112bc[];
extern char data_021112c4[];
extern char data_021112d0[];
extern char data_021112dc[];
extern char data_021112e4[];
extern char data_021112f0[];
extern char data_02111300[];
extern char data_0211130c[];
extern char data_02111314[];
extern char data_02111318[];
extern char data_02111328[];
extern char data_02111338[];
extern char data_02111344[];
extern char data_0211134c[];
extern char data_02111378[];
extern char data_02111380[];
extern char data_02111388[];
extern char data_0211138c[];
extern char data_02111390[];
extern char data_02111398[];
extern char data_021113a4[];
extern char data_021113b0[];
extern char data_021113bc[];
extern char data_021113c4[];
extern char data_021113ec[];
extern char data_021113f0[];
extern char data_021113f4[];
extern char data_021113fc[];
extern char data_02111404[];
extern char data_02111408[];
extern char data_02111410[];
extern char data_0211141c[];
extern char data_02111420[];
extern char data_02111428[];
extern char data_0211142c[];
extern char data_02111434[];
extern char data_0211143c[];
extern char data_02111440[];
extern char data_02111448[];
extern char data_02111450[];
extern char data_0211145c[];
extern char data_02111464[];
extern char data_02111468[];

int gpiStartProfileSearch(u8 **p, GPIOperation *x);
int gpiInitSearchData(void *p, GPISearchData **out, s32 type);
int gpiStartSearch(u8 **p, u32 a, u32 b, u32 c, u32 e);
int gpiProfileSearch(u8 **p, const char *s1, const char *s2, const char *s3, const char *s4, const char *s5, s32 v6, s32 v7, s32 v8, s32 v9, s32 v10);
int gpiOthersList(u8 **p, u32 a, u32 b, u32 c, u32 d, u32 e);
int gpiProcessSearch(Conn_020aa2f4 **conn, GPIOperation *op);
int gpiProcessSearches(u8 **p);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GP_GPISEARCH_H */
