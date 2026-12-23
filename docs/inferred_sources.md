# Byte-exact functions whose C is inferred

Every function here compiles to the ROM's bytes and passes the ROM SHA-1, but part of the
source is a device to get those bytes, or one of several spellings that all match. Do not
read these as evidence of what the original code looked like. Revisit them when a type,
macro or file boundary becomes known.

## Not plausible as original source

| Function | File | Why |
|---|---|---|
| UiDevice_Init | `src/w447/UiDevice_Init.c` | Unused parameters plus a dead write, only to get the bytes. |
| DWCUtilConfig_WriteSlot | `src/w675/DWCUtilConfig_WriteSlot.c` | Writes a 4-byte pointer into a `u8` local (undefined behaviour in C). |
| DWCUtilUsbSearch_Start | `src/w441/DWCUtilUsbSearch_Start.c` | Addresses sWork_util_usb_search as `&sWork_util_message_box[-1]`. Merge with src/w29/DWCUtilUsbSearch_Stop.c, which defines it. |
| DWCi_MOV_WH_ParentConnect | `src/w689/DWCi_MOV_WH_ParentConnect.c` | Assert-style `||` with an extra `?:` and `opt_optimizecontrolflow off`; the macro is unknown. |
| MB_Init | `src/w680/MB_Init.c` | `opt_lifetimes off`, and a global declared const but written through a cast. |
| TracksideCamera_FindNearest | `src/w680/TracksideCamera_FindNearest.c` | Volatile path pointer in the key inline. |
| TrackTable_AddTrack | `src/w633/TrackTable_AddTrack.c` | Two copies of one map template, plus casts that only keep dead stack slots. |
| RacerAnimator_Update | `src/w662/RacerAnimator_Update.c` | A volatile read forces the operand order of an add. |
| Race_Init | `src/w701/Race_Init.c` | `(u32)&` accessor and one volatile read. |
| GameData_UnlockAllChallenges | `src/w632/GameData_UnlockAllChallenges.c` | Namespace redeclaration to get a second pool word; the original file probably defined the global. |
| Hud_ctor | `src/w624/Hud_ctor.c` | Repeated dead zero stores; other dead statements would match too. |
| RenderList_UpdateView | `src/w611/RenderList_UpdateView.c` | `pad` local and a separate literal 2 under `opt_propagation off`. |
| NetErrorScreen_Show | `src/w681/NetErrorScreen_Show.c` | `extern T *const`; the original was probably a function-local static. |

## Static initialisers

32 of the 65 `__sinit_*` functions (`src/sinit/__sinit_*.c`, `src/w105`, `src/w106`) are plain
C functions placed in `.init` by a section pragma; their `.ctor` words stay in the gap object.
The original was C++ static initialisation. The other 33 (`src/sinit/*.cpp`) are real C++
statics whose initialiser and `.ctor` word the compiler generates.

## Smaller inferred details

| Function | File | Why |
|---|---|---|
| NNS_G2dRotZ | `src/w673/NNS_G2dRotZ.c` | Volatile index read. Not needed if the file defines currentMtxCachePos_.. itself, as src/w713/NNS_G2dScale.c does; merge the two. |
| RakuRaku_Start | `src/w682/RakuRaku_Start.c` | Two volatile stores. |
| MIi_TouchCachePages | `src/w677/MIi_TouchCachePages.c` | Dead assignment before the loop. |
| Script_SetMissionRank | `src/w678/Script_SetMissionRank.c` | `opt_common_subs off` inferred from the output only. |
| UiRenderer_DrawGouraudRect | `src/w644/UiRenderer_DrawGouraudRect.c` | Compiler version inferred (dsi/1.2); several later ones also match. |
| UiDevice_DrawQuad | `src/w652/UiDevice_DrawQuad.c` | Which opcode goes through a local is a free choice. |
| HudTimeDisplay_ctor | `src/w687/HudTimeDisplay_ctor.c` | Three spellings of one address; others also match. |
| DWCi_ProcessRecvMatchCommand | `src/w665/DWCi_ProcessRecvMatchCommand.c` | Declares DWCi_CheckResvCommand as returning u8; its own file says s32. |
| ghiEncryptorProcessSSLHandshake | `src/w618/ghiEncryptorProcessSSLHandshake.c` | Declares MD5Update non-void; its own file says void. |
| NetErrorMenu_Update | `src/w675/NetErrorMenu_Update.c` | Declares Pad_IsBJustPressed as `bool`; other files say BOOL. |
| DWCi_AUTH_RemakeWiFiID | `src/w680/DWCi_AUTH_RemakeWiFiID.c` | Argument of DWCi_BM_GetWiFiInfo inferred from r0 staying live. |
| ResultsPanel_ctor | `src/w680/ResultsPanel_ctor.c` | Argument of Heap_Push inferred the same way. |
| CPS_Resolve | `src/w712/CPS_Resolve.c` | One generator struct is split into two globals that reach each other by adjacency; 21 of the 33 statics have no symbol yet. |
| ModelAnimState_BlendPose | `src/w710/ModelAnimState_BlendPose.c` | Compiler version inferred (dsi/1.2); several later ones also match. |
| NNS_G2dScale | `src/w713/NNS_G2dScale.c` | Defines five .bss variables, of which only currentMtxCachePos_ has a symbol. |
| STAudio_FindSounder | `src/w700/STAudio_FindSounder.c` | Four .bss words are placeholders whose use is unknown. |
| OS_UnLockCartridge_veneer, RtcWaitBusy | `src/asm/` | Written as asm because no C form gave the register choice; hand-written origin is assumed. |
