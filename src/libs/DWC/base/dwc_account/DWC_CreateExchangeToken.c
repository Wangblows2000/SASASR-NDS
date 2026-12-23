#include <nitro/types.h>

#pragma thumb on

typedef struct {
    u32 w[3];
} UnkStruct_020753c8_id;

typedef struct {
    u32 f0;
    UnkStruct_020753c8_id f4;
    u8 pad10[0xc];
    u32 f1c;
} UnkStruct_020753c8;

void MI_CpuFill8(void *p, s32 v, u32 n);
BOOL DWCi_Acc_IsAuthentic(UnkStruct_020753c8 *c);
void DWCi_Acc_SetGsProfileId(UnkStruct_020753c8_id *p, u32 v);
void DWCi_Acc_SetFlag_DataType(UnkStruct_020753c8_id *p, u32 v);

void DWC_CreateExchangeToken(UnkStruct_020753c8 *c, UnkStruct_020753c8_id *id) {
    MI_CpuFill8(id, 0, sizeof(*id));
    if (DWCi_Acc_IsAuthentic(c)) {
        DWCi_Acc_SetGsProfileId(id, c->f1c);
        DWCi_Acc_SetFlag_DataType(id, 3);
        return;
    }
    *id = c->f4;
}

#pragma thumb reset
