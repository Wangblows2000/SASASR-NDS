#ifndef LIBS_GAMESPY_GHTTP_GHTTPPOST_H
#define LIBS_GAMESPY_GHTTP_GHTTPPOST_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/ghttp/ghttpMain.h"

typedef struct DArrayImplementation DArrayImplementation;
typedef struct GHIConnection GHIConnection;
typedef struct GHIDimeHeader GHIDimeHeader;
typedef struct GHIPostData GHIPostData;
typedef struct GHIPostPartLengths GHIPostPartLengths;
typedef struct GSXmlStreamWriterData GSXmlStreamWriterData;
typedef struct UnkConn_020a0fd8 UnkConn_020a0fd8;
typedef struct UnkConn_020a1858 UnkConn_020a1858;
typedef struct UnkDesc_020a1238 UnkDesc_020a1238;
typedef struct UnkEnt_020a1858 UnkEnt_020a1858;
typedef struct UnkHex_020a140c UnkHex_020a140c;
typedef struct UnkItem_020a1524 UnkItem_020a1524;
typedef struct UnkItem_020a1738 UnkItem_020a1738;
typedef struct UnkMem_020a1738 UnkMem_020a1738;
typedef struct UnkMem_020a1858 UnkMem_020a1858;
typedef struct UnkPart_020a1238 UnkPart_020a1238;
typedef struct UnkPost_020a0f78 UnkPost_020a0f78;
typedef struct UnkPost_020a0fd8 UnkPost_020a0fd8;
typedef struct UnkReq_020a0f78 UnkReq_020a0f78;
typedef struct UnkStream_020a1610 UnkStream_020a1610;
typedef struct UnkStruct_020a12b4 UnkStruct_020a12b4;

typedef enum GHIPostDataType {
    GHIString = 0,
    GHIFileDisk = 1,
    GHIFileMemory = 2,
    GHIXmlData = 3
} GHIPostDataType;

struct GHIDimeHeader {
    /* 000 */ u8 versionAndFlags;  /* 8 version 1, 4 first record, 2 last record */
    /* 001 */ u8 typeFormat;  /* 10h media type (files), 20h absolute URI (SOAP) */
    /* 002 */ u16 optionsLength;  /* 0 */
    /* 004 */ u16 idLength;  /* big endian */
    /* 006 */ u16 typeLength;  /* big endian */
    /* 008 */ u32 dataLength;  /* big endian */
};

struct GSXmlStreamWriterData {
    /* 000 */ char *data;  /* gsXmlWriterGetData */
    /* 004 */ s32 len;  /* gsXmlWriterGetDataLength */
};

struct GHIPostData {
    /* 000 */ GHIPostDataType type;
    /* 004 */ char *name;  /* form field name or DIME id */
    /* 008 */ union { struct { const char *string; s32 len; GHTTPBool invalidChars; s32 extendedChars; } string; struct { const char *filename; const char *contentType; const char *reportFilename; } fileDisk; struct { const char *buffer; s32 len; const char *contentType; const char *reportFilename; } fileMemory; struct { GSXmlStreamWriterData *xml; } xml; } data;
};

struct GHIPostPartLengths {
    /* 000 */ s32 xmlLen;  /* GHIXmlData: 12 for DIME, else 0 */
    /* 004 */ s32 endLen;  /* closing boundary: strlen + 4, 0 for DIME */
    /* 008 */ s32 fileLen;  /* file parts: strlen + 4ch, 12 for DIME */
    /* 00c */ s32 stringLen;  /* string parts: strlen + 2fh, 12 for DIME */
    /* 010 */ s32 boundaryLen;  /* strlen of the boundary line; 0 = not worked out yet */
};

struct UnkStream_020a1610 {
    u8 pad0[4];
    s32 pos;            /* 0x04 */
    void *file;         /* 0x08 */
    s32 size;           /* 0x0c */
};

struct UnkItem_020a1738 {
    u8 pad0[8];
    const char *data;   /* 0x08 */
    s32 len;            /* 0x0c */
};

struct UnkMem_020a1738 {
    UnkItem_020a1738 *it;   /* 0x00 */
    s32 pos;                /* 0x04 */
};

struct UnkPost_020a0fd8 {
    void *list;         /* 0x00 */
    u8 pad4[0x14 - 4];
    s32 raw;            /* 0x14 */
};

struct UnkConn_020a0fd8 {
    u8 pad0[0x160];
    UnkPost_020a0fd8 *post; /* 0x160 */
    void *lens;         /* 0x164 */
};

struct UnkPost_020a0f78 {
    DArrayImplementation *parts;
};

struct UnkReq_020a0f78 {
    u8 pad0[0x160];
    UnkPost_020a0f78 *post;     /* 0x160 */
};

struct UnkStruct_020a12b4 {
    u8 pad0[0x160];
    GHIPostPartLengths *form; /* 0x160 */
    DArrayImplementation *ents;           /* 0x164 */
    s32 unk168;             /* 0x168 */
    s32 unk16C;             /* 0x16c */
    s32 unk170;             /* 0x170 */
    s32 unk174;             /* 0x174 */
    s32 unk178;             /* 0x178 */
    s32 unk17C;             /* 0x17c */
    s32 unk180;             /* 0x180 */
};

struct UnkEnt_020a1858 {
    s32 type;           /* 0x00 */
    char *name;         /* 0x04 */
    void *buf;          /* 0x08 */
    s32 len;            /* 0x0c */
    char *val;          /* 0x10 */
    char *file;         /* 0x14 */
};

struct UnkMem_020a1858 {
    UnkEnt_020a1858 *ent;   /* 0x00 */
    s32 pos;                /* 0x04 */
    s32 unk8;               /* 0x08 */
    u32 unkc;               /* 0x0c */
};

struct UnkConn_020a1858 {
    u8 pad0[0x54];
    u8 send[0xc];               /* 0x54 */
    s32 unk60;                  /* 0x60 */
    s32 unk64;                  /* 0x64 */
    u8 pad68[0x160 - 0x68];
    GHIPostData *post;     /* 0x160 */
    u8 pad164[0x194 - 0x164];
    s32 unk194;                 /* 0x194 */
};

struct UnkDesc_020a1238 {
    s32 type;
};

struct UnkPart_020a1238 {
    UnkDesc_020a1238 *desc;     /* 0x00 */
    s32 size;                   /* 0x04 */
    void *file;                 /* 0x08 */
    s32 len;                    /* 0x0c */
};

struct UnkHex_020a140c {
    char c[4];
};

struct UnkItem_020a1524 {
    u8 pad0[8];
    void *data;         /* 0x08 */
};

#ifdef __cplusplus
extern "C" {
#endif

extern UnkHex_020a140c data_020fdfc4;
extern char data_0210f9c4[];
extern u8 data_0210fa08[];
extern u8 data_0210fa0c[];
extern u8 data_0210fa20[];
extern u8 data_0210fa64[];
extern u8 data_0210fa70[];
extern const char data_0210fa94[];
extern const char data_0210fabc[];
extern const char data_0210fac4[];
extern char data_0210faf0[];
extern const char data_0210fb04[];
extern const char data_0210fb08[];
extern const char data_0210fb10[];
extern const char data_0210fb38[];
extern const char data_0210fb64[];
extern const char data_0210fb94[];
extern char data_0210fbe8[];
extern char data_0210fbec[];
extern GHIPostPartLengths sPostPartLengths;

s32 ghiIsPostAutoFree(u8 *p0);
void ghiFreePost(u8 *p0);
s32 ghiPostGetContentType(s32 p0);
s32 ghiPostGetNoFilesContentLength(UnkReq_020a0f78 *r);
s32 ghiPostGetHasFilesContentLength(UnkConn_020a0fd8 *c);
s32 ghiPostGetContentLength(s32 p0);
BOOL ghiPostStateInit(UnkPart_020a1238 *p);
void ghiPostStateCleanup(u8 *p0);
BOOL ghiPostInitState(UnkStruct_020a12b4 *c);
void ghiPostCleanupState(GHIConnection *r);
BOOL ghiPostStringStateDoPosting(GHIPostPartLengths **pitem, GHIConnection *c);
BOOL ghiPostXmlStateDoPosting(UnkItem_020a1524 **pitem, GHIConnection *c);
s32 ghiPostFileDiskStateDoPosting(UnkStream_020a1610 *st, GHIConnection *c);
s32 ghiPostFileMemoryStateDoPosting(UnkMem_020a1738 *m, GHIConnection *c);
s32 ghiPostStateDoPosting(UnkMem_020a1858 *m, UnkConn_020a1858 *c, s32 a2, s32 a3);
s32 ghiPostDoPosting(GHIConnection *c);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_GAMESPY_GHTTP_GHTTPPOST_H */
