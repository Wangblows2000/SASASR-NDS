#include <nitro/types.h>
#include "libs/NitroWiFi/SOC/socl_list.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroWiFi/SOC/socl_cleanup.h"

#pragma thumb on

void SOCLi_SocketRegister(s32 p0) {
    SOCLi_SocketRegisterList(SOCLiSocketList, p0);
}

void SOCLi_SocketRegisterList(u8 *p0, s32 p1) {
    *(u32 *)((u8 *)p1 + 0xb8) = *(u32 *)p0;
    *(u32 *)p0 = p1;
}

void SOCLi_SocketRegisterTrash(s32 p0) {
    SOCLi_SocketRegisterList(SOCLiSocketListTrash, p0);
}

void SOCLi_SocketUnregister(s32 p0) {
    SOCLi_SocketUnregisterList((s32)SOCLiSocketList, p0);
}

void SOCLi_SocketUnregisterList(s32 p0, s32 p1) {
    s32 t0 = OS_DisableInterrupts();
    s32 t1 = (s32)SOCLi_SocketGetNextPtr((UnkStruct_Sock_SOCLi_SocketGetNextPtr **)p0, (UnkStruct_Sock_SOCLi_SocketGetNextPtr *)p1);
    if (t1 != 0) {
        *(u32 *)t1 = *(u32 *)((u8 *)p1 + 0xb8);
    }
    OS_RestoreInterrupts(t0);
}

UnkStruct_Sock_SOCLi_SocketGetNextPtr **SOCLi_SocketGetNextPtr(UnkStruct_Sock_SOCLi_SocketGetNextPtr **p, UnkStruct_Sock_SOCLi_SocketGetNextPtr *s) {
    u32 e = OS_DisableInterrupts();

    while (*p != NULL) {
        if (*p == s) {
            OS_RestoreInterrupts(e);
            return p;
        }
        p = &(*p)->next;
    }
    OS_RestoreInterrupts(e);
    return NULL;
}

void SOCLi_SocketUnregisterTrash(s32 p0) {
    SOCLi_SocketUnregisterList((s32)SOCLiSocketListTrash, p0);
}

BOOL SOCL_SocketIsInvalid(s32 s) {
    if (s <= 0 || SOCLi_SocketGetNextPtr((UnkStruct_Sock_SOCLi_SocketGetNextPtr **)&SOCLiSocketList, (UnkStruct_Sock_SOCLi_SocketGetNextPtr *)s) == NULL) {
        return TRUE;
    }
    return FALSE;
}

s32 SOCL_SocketIsInTrash(s32 p0) {
    s32 t0 = (s32)SOCLi_SocketGetNextPtr((UnkStruct_Sock_SOCLi_SocketGetNextPtr **)SOCLiSocketListTrash, (UnkStruct_Sock_SOCLi_SocketGetNextPtr *)p0);
    if (t0 != 0) {
        return 1;
    }
    return 0;
}

#pragma thumb reset

