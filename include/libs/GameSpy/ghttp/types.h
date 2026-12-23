#ifndef LIBS_GAMESPY_GHTTP_TYPES_H
#define LIBS_GAMESPY_GHTTP_TYPES_H

#include <nitro/types.h>
#include "base.h"
#include "libs/GameSpy/ghttp/ghttpMain.h"

typedef struct GHIConnection GHIConnection;
typedef struct GHIConnectionTable GHIConnectionTable;
typedef struct GHIEncryptor GHIEncryptor;
typedef struct gsSSL gsSSL;

typedef enum GHTTPEncryptionEngine {
    GHTTPEncryptionEngine_None = 0,
    GHTTPEncryptionEngine_GameSpy = 1
} GHTTPEncryptionEngine;

typedef s32 (*GHIEncryptorInitFunc)(GHIConnection *connection, GHIEncryptor *encryptor);

typedef s32 (*GHIEncryptorCleanupFunc)(GHIConnection *connection, GHIEncryptor *encryptor);

typedef s32 (*GHIEncryptorEncryptFunc)(GHIConnection *connection, GHIEncryptor *encryptor, const char *plain, s32 plainLen,
                                       char *encrypted, s32 *encryptedLen);

typedef s32 (*GHIEncryptorDecryptFunc)(GHIConnection *connection, GHIEncryptor *encryptor, char *encrypted, s32 *encryptedLen,
                                       char *decrypted, s32 *decryptedLen);

struct GHIEncryptor {
    /* 000 */ gsSSL *interface;
    /* 004 */ GHTTPEncryptionEngine engine;  /* 0 = no encryption */
    /* 008 */ GHTTPBool initialized;  /* set by the init function */
    /* 00c */ GHTTPBool sessionEstablished;  /* set by the server's change cipher spec */
    /* 010 */ GHIEncryptorInitFunc initFunc;
    /* 014 */ GHIEncryptorCleanupFunc cleanupFunc;
    /* 018 */ GHIEncryptorEncryptFunc encryptFunc;
    /* 01c */ GHIEncryptorDecryptFunc decryptFunc;
};

struct GHIConnectionTable {
    /* 000 */ s32 numSlots;  /* allocated connections */
    /* 004 */ s32 numConnections;  /* in use */
    /* 008 */ s32 nextUniqueID;
    /* 00c */ GHIConnection **connections;
};

#endif /* LIBS_GAMESPY_GHTTP_TYPES_H */
