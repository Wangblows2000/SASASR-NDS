#ifndef LIBS_GAMESPY_QR2_QR2_H
#define LIBS_GAMESPY_QR2_QR2_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/types.h"

typedef struct Buf_020b123c Buf_020b123c;
typedef struct Obj_020b0784 Obj_020b0784;
typedef struct Obj_020b123c Obj_020b123c;
typedef struct Obj_020b1444 Obj_020b1444;
typedef struct SOCKADDR_IN SOCKADDR_IN;
typedef struct UnkHost_020b0d4c UnkHost_020b0d4c;
typedef struct UnkMagic_020b15c8 UnkMagic_020b15c8;
typedef struct UnkStruct_020b09f4 UnkStruct_020b09f4;
typedef struct UnkStruct_020b0a9c UnkStruct_020b0a9c;
typedef struct UnkStruct_020b0b84 UnkStruct_020b0b84;
typedef struct UnkStruct_020b0f74_ctx UnkStruct_020b0f74_ctx;
typedef struct UnkStruct_020b0fd4 UnkStruct_020b0fd4;
typedef struct UnkStruct_020b15c8 UnkStruct_020b15c8;
typedef struct UnkStruct_020b168c UnkStruct_020b168c;
typedef struct UnkStruct_020b16c8 UnkStruct_020b16c8;
typedef struct UnkStruct_020b180c UnkStruct_020b180c;
typedef struct UnkStruct_020b185c UnkStruct_020b185c;
typedef struct UnkStruct_020b1890 UnkStruct_020b1890;
typedef struct UnkStruct_020b1c1c UnkStruct_020b1c1c;
typedef struct UnkStruct_020b1c98 UnkStruct_020b1c98;
typedef struct qr2_buffer_s qr2_buffer_s;
typedef struct qr2_implementation_s qr2_implementation_s;
typedef struct qr2_ipverify_info_s qr2_ipverify_info_s;
typedef struct qr2_keybuffer_s qr2_keybuffer_s;
typedef struct qr2_splitquery_progress_t qr2_splitquery_progress_t;
typedef struct qr2_buffer_s *qr2_buffer_t;
typedef struct qr2_keybuffer_s *qr2_keybuffer_t;

#define MATCHUP_PORT          27901         /* 0x6cfd */
#define NN_PROTVER            3
#define INIT_RETRY_TIME       500           /* ms, maxRetryCount 10 */
#define PING_RETRY_TIME       700           /* maxRetryCount 12 */
#define PARTNER_WAIT_TIME     10000
#define FINISHED_IDLE_TIME    5000
#define REPORT_RETRY_TIME     1000          /* maxRetryCount 5 */
#define MASTER_PORT              27900      /* 0x6cfc */
#define MAX_DATA_SIZE            1400       /* 0x578 */
#define REQUEST_KEY_LEN          4
#define MAX_LOCAL_IP             5
#define RECENT_CLIENT_MESSAGES_TO_TRACK 10
#define QR2_IPVERIFY_ARRAY_SIZE  200
#define QR2_IPVERIFY_TIMEOUT     4000       /* ms */
#define QR2_IPVERIFY_MAXDUPLICATES 5
#define HB_TIME                  60000      /* ms */
#define FIRST_HB_TIME            10000      /* retry without challenge */
#define MIN_STATECHANGED_HB_TIME 10000
#define KA_TIME                  20000
#define MAX_FIRST_COUNT          4
#define QR2_OPTION_USE_QUERY_CHALLENGE 0x80
#define MAX_REGISTERED_KEYS      254
#define NUM_RESERVED_KEYS        50
#define MAX_RECVFROM_SIZE 0x800
#define MAX_QUERY_MSEC    2500

typedef enum NegotiateError {
    ne_noerror = 0,
    ne_allocerror = 1,
    ne_socketerror = 2,
    ne_dnserror = 3
} NegotiateError;

typedef enum qr2_key_type {
    key_server = 0,
    key_player = 1,
    key_team = 2,
    key_type_count = 3
} qr2_key_type;

typedef enum qr2_error_t {
    e_qrnoerror = 0,
    e_qrwsockerror = 1,
    e_qrbinderror = 2,
    e_qrdnserror = 3,
    e_qrconnerror = 4,
    e_qrnochallengeerror = 5
} qr2_error_t;

struct qr2_buffer_s {
    /* 000 */ char buffer [MAX_DATA_SIZE];
    /* 578 */ s32 len;
};

struct qr2_ipverify_info_s {
    /* 000 */ SOCKADDR_IN addr;  /* addr.addr 0 = free */
    /* 008 */ u32 challenge;
    /* 00c */ u32 createtime;  /* ms */
};

typedef void (*qr2_serverkeycallback_t)(s32 keyid, qr2_buffer_t outbuf, void *userdata);

typedef void (*qr2_playerteamkeycallback_t)(s32 keyid, s32 index, qr2_buffer_t outbuf, void *userdata);

typedef void (*qr2_keylistcallback_t)(qr2_key_type keytype, qr2_keybuffer_t keybuffer, void *userdata);

typedef s32 (*qr2_countcallback_t)(qr2_key_type keytype, void *userdata);

typedef void (*qr2_adderrorcallback_t)(qr2_error_t error, char *errmsg, void *userdata);

typedef void (*qr2_natnegcallback_t)(s32 cookie, void *userdata);

typedef void (*qr2_clientmessagecallback_t)(char *data, s32 len, void *userdata);

typedef void (*qr2_publicaddresscallback_t)(u32 ip, u16 port, void *userdata);

struct qr2_implementation_s {
    /* 000 */ SOCKET hbsock;
    /* 004 */ char gamename [64];
    /* 044 */ char secret_key [64];
    /* 084 */ char instance_key [REQUEST_KEY_LEN];  /* four random values 0..254 */
    /* 088 */ qr2_serverkeycallback_t server_key_callback;
    /* 08c */ qr2_playerteamkeycallback_t player_key_callback;
    /* 090 */ qr2_playerteamkeycallback_t team_key_callback;
    /* 094 */ qr2_keylistcallback_t key_list_callback;
    /* 098 */ qr2_countcallback_t playerteam_count_callback;
    /* 09c */ qr2_adderrorcallback_t adderror_callback;
    /* 0a0 */ qr2_natnegcallback_t nn_callback;
    /* 0a4 */ qr2_clientmessagecallback_t cm_callback;
    /* 0a8 */ qr2_publicaddresscallback_t pa_callback;
    /* 0ac */ u32 lastheartbeat;  /* ms, 0 = none sent */
    /* 0b0 */ u32 lastka;  /* last keepalive or heartbeat */
    /* 0b4 */ s32 userstatechangerequested;  /* a state change waits for the 10 s limit */
    /* 0b8 */ s32 listed_state;  /* 1.. heartbeats without answer, 0 listed, -1 add error received */
    /* 0bc */ s32 ispublic;  /* 0 = LAN only, no heartbeats */
    /* 0c0 */ s32 qport;  /* sent as localport */
    /* 0c4 */ s32 read_socket;  /* always 0 here: the socket belongs to the caller */
    /* 0c8 */ s32 nat_negotiate;  /* sent as natneg */
    /* 0cc */ SOCKADDR_IN hbaddr;  /* master server */
    /* 0d4 */ void (*cdkeyprocess)(char *buf, s32 len, SOCKADDR_IN *fromaddr);  /* packets that start with ';'; always NULL here */
    /* 0d8 */ s32 client_message_keys[RECENT_CLIENT_MESSAGES_TO_TRACK];  /* start value -1 */
    /* 100 */ s32 cur_message_key;
    /* 104 */ u32 publicip;  /* network order */
    /* 108 */ u16 publicport;  /* host order */
    /* 10a */ u16 pad_10a;
    /* 10c */ void *udata;
    /* 110 */ u8 backendoptions;  /* QR2_OPTION_*, from the challenge packet */
    /* 111 */ u8 pad_111[3];
    /* 114 */ struct qr2_ipverify_info_s ipverify[QR2_IPVERIFY_ARRAY_SIZE];
};

struct qr2_keybuffer_s {
    /* 000 */ u8 keys[0x100];  /* key ids */
    /* 100 */ s32 numkeys;  /* at most 254 */
};

struct qr2_splitquery_progress_t {
    /* 000 */ qr2_key_type mCurKeyType;  /* 3 = finished */
    /* 004 */ s32 mCurPacketNum;  /* sent as one byte, bit 0x80 marks the last packet; limit 7 */
    /* 008 */ s32 mCurKeyIndex;
    /* 00c */ s32 mCurSubCount;  /* players or teams */
    /* 010 */ s32 mCurSubIndex;
    /* 014 */ struct qr2_keybuffer_s mKeyBuffer;
};

struct UnkStruct_020b0f74_ctx {
    u8 pad[0x44];
    char key[1];
};

struct UnkHost_020b0d4c {
    u8 pad[0xc];
    u32 **list;
};

struct UnkStruct_020b0fd4 {
    u8 pad[0xa8];
    void (*cb)(u32 ip, u16 port, void *arg);
    u8 padac[0x58];
    u32 ip;
    u16 port;
    u16 pad10a;
    void *arg;
};

struct UnkStruct_020b180c {
    u8 pad[0x114];
    qr2_ipverify_info_s tab[200];
};

struct UnkStruct_020b09f4 {
    s32 sock;
    u8 pad[0xc0];
    u32 fc4;
};

struct UnkStruct_020b0a9c {
    s32 sock;
    u8 pad04[0x98];
    void (*f9c)(s32, const char *, void *);
    u8 pada0[0xc];
    u32 fac;
    u32 fb0;
    s32 fb4;
    s32 fb8;
    u8 padbc[0x50];
    void *f10c;
};

struct UnkStruct_020b185c {
    u8 pad[0x114];
    qr2_ipverify_info_s tab[200];
};

struct Obj_020b0784 {
    s32 f0;             /* 0x000 */
    char name[0x40];    /* 0x004 */
    char key[0x40];     /* 0x044 */
    u8 rnd[4];          /* 0x084 */
    s32 f88;            /* 0x088 */
    s32 f8c;            /* 0x08c */
    s32 f90;            /* 0x090 */
    s32 f94;            /* 0x094 */
    s32 f98;            /* 0x098 */
    s32 f9c;            /* 0x09c */
    s32 fa0;            /* 0x0a0 */
    s32 fa4;            /* 0x0a4 */
    s32 fa8;            /* 0x0a8 */
    s32 fac;            /* 0x0ac */
    s32 fb0;            /* 0x0b0 */
    s32 fb4;            /* 0x0b4 */
    s32 fb8;            /* 0x0b8 */
    s32 fbc;            /* 0x0bc */
    s32 fc0;            /* 0x0c0 */
    s32 fc4;            /* 0x0c4 */
    s32 fc8;            /* 0x0c8 */
    u8 fcc[4];          /* 0x0cc */
    u32 ip;             /* 0x0d0 */
    s32 fd4;            /* 0x0d4 */
    s32 fd8[10];        /* 0x0d8 */
    s32 f100;           /* 0x100 */
    s32 f104;           /* 0x104 */
    u16 f108;           /* 0x108 */
    u8 pad10a[2];
    s32 f10c;           /* 0x10c */
    u8 f110;            /* 0x110 */
    u8 pad111[3];
    u8 tab[0xc80];      /* 0x114 */
};

struct UnkStruct_020b1890 {
    s32 sock;
    u8 pad4[0x80];
    s8 key[4];
    u8 pad88[0x14];
    void (*cb)(s32 type, char *data, void *arg);
    u8 pada0[8];
    s32 fa8;
    u8 padac[0xc];
    s32 fb8;
    u8 padbc[0x18];
    void (*rawcb)(char *pkt, s32 len, void *from);
    u8 padd8[0x10c - 0xd8];
    void *arg;
    u8 flags;
};

struct UnkStruct_020b16c8 {
    u8 pad0[0x110];
    u8 flags;
    u8 pad111[3];
    qr2_ipverify_info_s e[200];
};

struct UnkStruct_020b0b84 {
    u8 pad[0xac];
    u32 fac;
    u32 pad_b0;
    u32 fb4;
    u32 pad_b8;
    u32 fbc;
};

struct Buf_020b123c {
    u8 data[0x578];
    s32 len;            /* 0x578 */
};

typedef void (*KeyCb_020b123c)(s32 key, Buf_020b123c *buf, void *ud);

typedef void (*IdxCb_020b123c)(s32 key, s32 idx, Buf_020b123c *buf, void *ud);

typedef void (*ListCb_020b123c)(s32 type, qr2_keybuffer_s *keys, void *ud);

typedef s32 (*CountCb_020b123c)(s32 type, void *ud);

struct Obj_020b123c {
    u8 pad0[0x88];
    KeyCb_020b123c serverKey;       /* 0x88 */
    IdxCb_020b123c playerKey;       /* 0x8c */
    IdxCb_020b123c teamKey;         /* 0x90 */
    ListCb_020b123c keyList;        /* 0x94 */
    CountCb_020b123c count;         /* 0x98 */
    u8 pad9c[0x10c - 0x9c];
    void *ud;                       /* 0x10c */
};

struct UnkStruct_020b168c {
    u8 pad[0xd8];
    s32 hist[10];
    s32 idx;
};

struct UnkMagic_020b15c8 {
    u8 b[6];
};

struct UnkStruct_020b15c8 {
    u8 pad0[0xa0];
    void (*fa0)(u32, void *);
    void (*fa4)(u8 *, s32, void *);
    u8 pada8[0x64];
    void *f10c;
};

struct Obj_020b1444 {
    s32 sock;
};

struct UnkStruct_020b1c98 {
    s32 sock;
    char f4[0x80];
    u8 f84[0x24];
    s32 fa8;
    u32 fac;
    u32 fb0;
    u32 fb4;
    u8 padb8[8];
    s32 fc0;
    u8 padc4[4];
    s32 fc8;
    u8 fcc[0x104 - 0xcc];
    s32 f104;
    u16 f108;
};

struct UnkStruct_020b1c1c {
    s32 sock;
    u8 pad4[0x80];
    u8 f84[0x2c];
    u32 fb0;
    u8 padb4[0x18];
    u8 fcc[8];
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkMagic_020b15c8 kNatNegMagic_qr2;
extern u8 current_rec[];
extern Obj_020b0784 static_rec;
extern char data_021128b0[];
extern char data_021128c4[];
extern char data_021128e4[];
extern char data_021128f8[];
extern char data_02112918[];
extern u8 data_02112948[];
extern u8 data_0211296c[];
extern u8 data_02112994[];
extern char data_021129bc[];
extern char data_021129e0[];
extern char data_02112a20[];
extern char data_02112a5c[];
extern char data_02112a70[];
extern char data_02112ab0[];
extern char data_02112ae8[];
extern char data_02112b04[];
extern char data_02112b3c[];
extern u8 data_02112b6c[];
extern char data_02112b80[];
extern char data_02112b84[];
extern char data_02112b94[];
extern char data_02112ba0[];
extern char data_02112bc4[];
extern char data_02112bcc[];
extern char data_02112bd0[];
extern char data_02112bdc[];
extern char data_02112c18[];
extern char data_02112c54[];
extern char data_02112c90[];
extern char data_02112ccc[];
extern char data_02112cfc[];
extern char data_02112d28[];
extern char data_02112d50[];
extern char data_02112d6c[];
extern char data_02112d84[];
extern char data_02112dac[];
extern char data_02112de8[];
extern char data_02112e10[];
extern char data_02112e2c[];
extern char data_02112e4c[];
extern char data_02112e54[];
extern char data_02112e74[];
extern char data_02112ea4[];
extern char data_02112ec0[];
extern char data_02112ee0[];
extern char data_02112f04[];
extern char data_02112f24[];
extern char data_02112f4c[];
extern char data_02112f68[];
extern char data_02112f74[];
extern char data_02112f80[];
extern char data_02112f88[];
extern char data_02112f8c[];
extern char data_02112f90[];
extern char data_02112fa0[];
extern char data_02112fac[];
extern char data_02112fb8[];
extern char data_02112fc4[];
extern s32 num_local_ips;
extern void *local_ip_list[];
extern char qr2_hostname[];
extern char sRecvBuffer_qr2[];

s32 qr2_init_socketA(Obj_020b0784 **pp, s32 a1, s32 a2, const char *name, const char *key, s32 s1, s32 s2, s32 s3, s32 s4, s32 s5, s32 s6, s32 s7, s32 s8, s32 s9);
void qr2_register_natneg_callback(s32 p0, s32 p1);
void qr2_register_clientmessage_callback(s32 p0, s32 p1);
void qr2_register_publicaddress_callback(s32 p0, s32 p1);
void qr2_think(s32 p0);
void qr2_check_queries(UnkStruct_020b09f4 *c);
void qr2_check_send_heartbeat(UnkStruct_020b0a9c *c);
void qr2_send_statechanged(UnkStruct_020b0b84 *c);
void qr2_shutdown(s32 p0);
BOOL qr2_keybuffer_add(qr2_keybuffer_s *b, s32 v);
void qr2_buffer_add_int(void *b, s32 v);
BOOL qr2_buffer_addA(qr2_buffer_s *b, const char *s);
void enum_local_ips(void);
BOOL get_sockaddrin_qr2(const char *name, s32 port, qr2_ipverify_info_s *sa, UnkHost_020b0d4c **out);
void swap_byte_qr2(u8 *p0, u8 *p1);
u8 encode_ct(u32 v);
void gs_encode(const u8 *src, s32 len, u8 *dst);
void gs_encrypt(const u8 *key, s32 keylen, u8 *data, s32 len);
void qr2_write_packet_header(u8 *p0, s32 p1, u8 *p2);
void compute_challenge_response(UnkStruct_020b0f74_ctx *ctx, qr2_buffer_s *b, const s8 *str, s32 len);
void handle_public_address(UnkStruct_020b0fd4 *c, const char *str);
void qr_build_partial_query_reply(qr2_implementation_s *o, qr2_buffer_s *buf, s32 type, s32 nkeys, u8 *keys);
void qr_build_query_reply(void *a, void *b, s32 c0, s32 d0, s32 c1, s32 d1, s32 c2, s32 d2);
BOOL qr_build_split_query_reply(Obj_020b123c *o, Buf_020b123c *buf, qr2_splitquery_progress_t *st);
void qr_process_query(Obj_020b1444 *o, qr2_buffer_s *buf, u8 *data, s32 len, void *from);
void qr_process_client_message(UnkStruct_020b15c8 *c, u8 *buf, s32 len);
BOOL qr_got_recent_message(UnkStruct_020b168c *c, s32 v);
BOOL qr2_process_ip_verify(UnkStruct_020b16c8 *c, s32 a1, SOCKADDR_IN *from);
BOOL qr2_check_ip_verify(UnkStruct_020b180c *c, SOCKADDR_IN *sa, u32 id);
void qr2_expire_ip_verify(UnkStruct_020b185c *c);
void qr2_parse_queryA(UnkStruct_020b1890 *c, char *pkt, s32 len, void *from);
void send_keepalive(UnkStruct_020b1c1c *c);
void send_heartbeat(UnkStruct_020b1c98 *c, s32 arg);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_QR2_QR2_H */
