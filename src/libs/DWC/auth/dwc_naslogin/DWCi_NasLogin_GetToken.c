#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x4a];
    char name[0x12d];
    char code[9];
    u8 pad180[0x44];
} UnkStruct_02071344;

void DWC_Auth_GetResult(UnkStruct_02071344 *out);
char *strncpy(char *dst, const char *src, u32 n);

void DWCi_NasLogin_GetToken(char *name, char *code) {
    UnkStruct_02071344 info;
    DWC_Auth_GetResult(&info);
    strncpy(name, info.name, sizeof(info.name));
    name[sizeof(info.name) - 1] = 0;
    strncpy(code, info.code, sizeof(info.code));
    code[sizeof(info.code) - 1] = 0;
}

#pragma thumb reset
