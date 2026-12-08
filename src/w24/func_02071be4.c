#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u8 pad0[0x4a];
    char name[0x12d];
    char code[9];
    u8 pad180[0x44];
} UnkStruct_02071344;

void func_02071344(UnkStruct_02071344 *out);
char *func_020e3818(char *dst, const char *src, u32 n);

void func_02071be4(char *name, char *code) {
    UnkStruct_02071344 info;
    func_02071344(&info);
    func_020e3818(name, info.name, sizeof(info.name));
    name[sizeof(info.name) - 1] = 0;
    func_020e3818(code, info.code, sizeof(info.code));
    code[sizeof(info.code) - 1] = 0;
}

#pragma thumb reset
