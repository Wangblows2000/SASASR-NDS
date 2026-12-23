#ifndef LIBS_GAMESPY_NATNEG_NATIFY_H
#define LIBS_GAMESPY_NATNEG_NATIFY_H

#include <nitro/types.h>
#include "base.h"

typedef struct AddressMapping AddressMapping;
typedef struct Flags_020af424 Flags_020af424;
typedef struct NAT NAT;
typedef struct NatifyStatics NatifyStatics;

#define NATIFY_TIMEOUT 10000                /* ms, 020afef0 */

typedef enum NatifyPacket {
    packet_map1a = 0,
    packet_map1b = 1,
    packet_map2 = 2,
    packet_map3 = 3,
    NUM_PACKETS = 4
} NatifyPacket;

typedef enum NatType {
    no_nat = 0,
    firewall_only = 1,
    full_cone = 2,
    restricted_cone = 3,
    port_restricted_cone = 4,
    symmetric = 5,
    unknown = 6
} NatType;

typedef enum NatPromiscuity {
    promiscuous = 0,
    not_promiscuous = 1,
    port_promiscuous = 2,
    ip_promiscuous = 3,
    promiscuity_not_applicable = 4
} NatPromiscuity;

typedef enum NatMappingScheme {
    unrecognized = 0,
    private_as_public = 1,
    consistent_port = 2,
    incremental = 3,
    mixed = 4
} NatMappingScheme;

struct AddressMapping {
    /* 000 */ u32 privateIp;  /* GetLocalIP, network order */
    /* 004 */ u16 privatePort;  /* host order */
    /* 006 */ u16 pad_6;
    /* 008 */ u32 publicIp;  /* as seen by the server, from the ADDRESS REPLY */
    /* 00c */ u16 publicPort;  /* host order */
    /* 00e */ u16 pad_e;
};

struct NAT {
    /* 000 */ u8 unk_0[0x80];  /* no access; brand[32], model[32], firmware[64] in the SDK */
    /* 080 */ BOOL ipRestricted;  /* cleared when the ERT from another address arrives */
    /* 084 */ BOOL portRestricted;  /* cleared when the ERT from another port arrives */
    /* 088 */ NatPromiscuity promiscuity;
    /* 08c */ NatType natType;
    /* 090 */ NatMappingScheme mappingScheme;
    /* 094 */ AddressMapping mappings[NUM_PACKETS];  /* index NatifyPacket */
    /* 0d4 */ BOOL qr2Compatible;  /* 0 if mapping 3 is known and its public port differs from mapping 0 */
};

struct NatifyStatics {
    /* 000 */ BOOL gotADDRESS3;  /* reply number 3 */
    /* 004 */ BOOL gotERT3;  /* unsolicited, other port */
    /* 008 */ BOOL gotERT2;  /* unsolicited, other address */
    /* 00c */ BOOL gotERT1;  /* solicited */
    /* 010 */ BOOL gotADDRESS1b;  /* reply 1 */
    /* 014 */ BOOL gotADDRESS2;  /* reply 2 */
    /* 018 */ BOOL gotADDRESS1a;  /* reply 0 */
    /* 01c */ s32 stringIndex;  /* (ours) 0/1, which address string buffer comes next */
};

struct Flags_020af424 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    s32 f18;
};

#ifdef __cplusplus
extern "C" {
#endif

extern char data_02111738[];
extern char data_02111740[];
extern char data_02111744[];
extern u8 data_02111748[];
extern u8 data_0211176c[];
extern char data_0211178c[];
extern char data_021117a4[];
extern char data_021117c8[];
extern char data_021117f8[];
extern char data_02111828[];
extern Flags_020af424 sStatics_NATify;
extern char sAddressStrings_NATify[2][22];
extern u8 sRecvBuffer_NATify[];

char *AddressToString_NATify(u32 addr, u16 port, char *buf);
u32 GetLocalIP_NATify(void);
u16 GetLocalPort_NATify(s32 sock);
void LogMapping(u8 *p0);
BOOL NatifyProcessReplies(s32 sock, NAT *neg);
void NatifyThink(void);
BOOL DetermineNatType(NAT *n);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_NATNEG_NATIFY_H */
