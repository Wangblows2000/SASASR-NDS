#include <nitro/types.h>

typedef struct {
    u32 addr;
} UnkStruct_InAddr;

extern char sInetNtoABuffer_soc[16];
char *SOC_InetNtoP(s32 af, const void *src, char *dst, u32 size);

#pragma thumb on

char *SOC_InetNtoA(UnkStruct_InAddr in) {
    SOC_InetNtoP(2, &in, sInetNtoABuffer_soc, 16);
    return sInetNtoABuffer_soc;
}

#pragma thumb reset
