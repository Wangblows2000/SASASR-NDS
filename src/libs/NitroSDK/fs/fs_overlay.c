#include <nitro/types.h>
#include "libs/NitroSDK/fs/fs_overlay.h"
#include "libs/NitroSDK/fs/fs_archive.h"
#include "libs/NitroSDK/math/sha1.h"
#include "libs/NitroSDK/mi/mi_memory.h"
#include "libs/NitroSDK/os/os_boot_type.h"
#include "libs/NitroSDK/os/os_system.h"
#include "libs/NitroSDK/os/os_terminate_proc.h"

#pragma thumb on

void FSi_InitOverlay(void) {
    if (OS_GetBootType() == 2) {
        sRomArchive_fs_overlay.ovt9.offset = -1;
        sRomArchive_fs_overlay.ovt9.length = 0;
        sRomArchive_fs_overlay.ovt7.offset = -1;
        sRomArchive_fs_overlay.ovt7.length = 0;
    } else {
        sRomArchive_fs_overlay.ovt9.offset = 0;
        sRomArchive_fs_overlay.ovt9.length = 0;
        sRomArchive_fs_overlay.ovt7.offset = 0;
        sRomArchive_fs_overlay.ovt7.length = 0;
    }
    sRomArchive_fs_overlay.digestKey = fsi_def_digest_key;
    sRomArchive_fs_overlay.digestKeyLength = 0x40;
    sRomArchive_fs_overlay.romArchive = FS_FindArchive(data_02113a68, (const char *)3);
}

BOOL FSi_CompareDigest(const u32 *digest, const void *data, u32 len, BOOL lock) {
    u32 hash[5];
    u8 ctx[0x40];
    s32 old = 0;
    u32 i;
    MI_CpuFill8(hash, 0, sizeof(hash));
    MI_CpuCopy8(sRomArchive_fs_overlay.digestKey, ctx, sRomArchive_fs_overlay.digestKeyLength);
    if (lock) {
        old = MATHi_SetOverlayTableMode(1);
    }
    MATH_CalcHMACSHA1(hash, data, len, ctx, sRomArchive_fs_overlay.digestKeyLength);
    if (lock) {
        MATHi_SetOverlayTableMode(old);
    }
    for (i = 0; i < sizeof(hash); i += 4) {
        if (*(u32 *)((u8 *)hash + i) != *(u32 *)((u8 *)digest + i)) {
            break;
        }
    }
    return i == sizeof(hash);
}

#pragma thumb reset

// asm: thumb handler registration; compares against a link-time constant pool word (0, no reloc)

#pragma thumb on

asm void FS_AttachOverlayTable(int a, void *b, u32 c) {
    push {r4, r5, r6, lr}
    add r6, r1, #0
    add r4, r0, #0
    add r5, r2, #0
    cmp r6, #0
    beq @set
    cmp r4, #0
    bne @set
    ldr r0, =0x0
    lsl r2, r0, #5
    cmp r5, r2
    beq @chk
    cmp r5, r2
    beq @chk
    b @fail
@chk:
    ldr r0, =SDK_OVERLAY_DIGEST
    add r1, r6, #0
    mov r3, #1
    bl FSi_CompareDigest
    cmp r0, #0
    bne @set
@fail:
    bl OS_Terminate
@set:
    cmp r4, #0
    bne @alt
    ldr r4, =fsi_ovt9
    b @go
@alt:
    ldr r4, =fsi_ovt7
@go:
    bl OS_DisableInterrupts
    str r6, [r4]
    str r5, [r4, #4]
    bl OS_RestoreInterrupts
    pop {r4, r5, r6, pc}
}

#pragma thumb reset

