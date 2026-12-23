#ifndef LIBS_DWC_UTIL_UTIL_TASK_H
#define LIBS_DWC_UTIL_UTIL_TASK_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/mov_mbp.h"
#include "libs/DWC/util/mov_wh.h"
#include "libs/DWC/util/util_usb_search.h"
#include "libs/NitroSDK/mb/mb_gameinfo.h"
#include "libs/NitroSDK/mb/mb_wm.h"
#include "libs/NitroSDK/os/os_thread.h"

typedef struct DWCUtilCanvas DWCUtilCanvas;
typedef struct DWCUtilCanvasSize DWCUtilCanvasSize;
typedef struct DWCUtilInput DWCUtilInput;
typedef struct DWCUtilInputState DWCUtilInputState;
typedef struct DWCUtilIrqSaved DWCUtilIrqSaved;
typedef struct DWCUtilList DWCUtilList;
typedef struct DWCUtilListNode DWCUtilListNode;
typedef struct DWCUtilMessageBoxWork DWCUtilMessageBoxWork;
typedef struct DWCUtilObject DWCUtilObject;
typedef struct DWCUtilRomRange DWCUtilRomRange;
typedef struct DWCUtilStack DWCUtilStack;
typedef struct DWCUtilStepBarState DWCUtilStepBarState;
typedef struct DWCUtilStepBarWork DWCUtilStepBarWork;
typedef struct DWCUtilTask DWCUtilTask;
typedef struct DWCUtilTaskList DWCUtilTaskList;
typedef struct DWCUtilUsbConnector DWCUtilUsbConnector;
typedef struct DWCUtilUsbSearchWork DWCUtilUsbSearchWork;
typedef struct DWCi_MOV_MBPWork DWCi_MOV_MBPWork;
typedef struct DWCi_MOV_ParentParam DWCi_MOV_ParentParam;
typedef struct DWCi_MOV_ParentWork DWCi_MOV_ParentWork;
typedef struct DWCi_MOV_WHWork DWCi_MOV_WHWork;
typedef struct MBGameRegistry MBGameRegistry;
typedef struct MBPChildInfo MBPChildInfo;
typedef struct MovPacket MovPacket;
typedef struct UsbConnectorSsid UsbConnectorSsid;
typedef struct WMScanExParam WMScanExParam;

#define STEP_BAR_SPRITE_COUNT 5                         /* step 1, arrow, step 2, arrow, step 3 */
#define STEP_BAR_SPEED 8                                /* pixels per frame */
#define DWCi_MOV_WH_ERRCODE_NO_RADIO 0x18               /* no channel left to measure */
#define MOV_BLOCK_SIZE 0x40
#define MOV_BLOCK_COUNT 16                              /* 400h bytes = 4 records of 100h */

typedef enum DWCUtilUsbSearchEvent {
    USB_SEARCH_NONE = 0,
    USB_SEARCH_ACCEPTED = 1,
    USB_SEARCH_SEVERAL = 2,
    USB_SEARCH_UNK_3 = 3
} DWCUtilUsbSearchEvent;

typedef enum DWCUtilMessageBoxLayout {
    MESSAGE_BOX_TWO_BUTTONS = 0,
    MESSAGE_BOX_ONE_BUTTON = 1,
    MESSAGE_BOX_EDIT_TWO_BUTTONS = 2,
    MESSAGE_BOX_EDIT_ONE_BUTTON = 3,
    MESSAGE_BOX_MOVE_CONFIRM = 4,
    MESSAGE_BOX_AUTO_CLOSE = 5
} DWCUtilMessageBoxLayout;

typedef enum DWCi_MOV_MBPStateCode {
    DWCi_MOV_MBP_STATE_STOP = 0,
    DWCi_MOV_MBP_STATE_IDLE = 1,
    DWCi_MOV_MBP_STATE_ENTRY = 2,
    DWCi_MOV_MBP_STATE_DATASENDING = 3,
    DWCi_MOV_MBP_STATE_REBOOTING = 4,
    DWCi_MOV_MBP_STATE_COMPLETE = 5,
    DWCi_MOV_MBP_STATE_CANCEL = 6,
    DWCi_MOV_MBP_STATE_ERROR = 7
} DWCi_MOV_MBPStateCode;

typedef enum DWCi_MOV_MBPBmpType {
    MBP_BMPTYPE_CONNECT = 0,
    MBP_BMPTYPE_REQUEST = 1,
    MBP_BMPTYPE_ENTRY = 2,
    MBP_BMPTYPE_DOWNLOADING = 3,
    MBP_BMPTYPE_BOOTABLE = 4,
    MBP_BMPTYPE_REBOOT = 5
} DWCi_MOV_MBPBmpType;

typedef enum DWCi_MOV_MBPChildState {
    MBP_CHILDSTATE_NONE = 0,
    MBP_CHILDSTATE_CONNECTING = 1,
    MBP_CHILDSTATE_REQUEST = 2,
    MBP_CHILDSTATE_ENTRY = 3,
    MBP_CHILDSTATE_DOWNLOADING = 4,
    MBP_CHILDSTATE_BOOTABLE = 5,
    MBP_CHILDSTATE_REBOOT = 6
} DWCi_MOV_MBPChildState;

typedef enum DWCi_MOV_WHSysState {
    DWCi_MOV_WH_SYSSTATE_STOP = 0,
    DWCi_MOV_WH_SYSSTATE_IDLE = 1,
    DWCi_MOV_WH_SYSSTATE_SCANNING = 2,
    DWCi_MOV_WH_SYSSTATE_BUSY = 3,
    DWCi_MOV_WH_SYSSTATE_CONNECTED = 4,
    DWCi_MOV_WH_SYSSTATE_DATASHARING = 5,
    DWCi_MOV_WH_SYSSTATE_KEYSHARING = 6,
    DWCi_MOV_WH_SYSSTATE_MEASURECHANNEL = 7,
    DWCi_MOV_WH_SYSSTATE_CONNECT_FAIL = 8,
    DWCi_MOV_WH_SYSSTATE_ERROR = 9,
    DWCi_MOV_WH_SYSSTATE_FATAL = 10
} DWCi_MOV_WHSysState;

typedef enum DWCi_MOV_WHConnectMode {
    DWCi_MOV_WH_CONNECTMODE_MP_PARENT = 0,
    DWCi_MOV_WH_CONNECTMODE_MP_CHILD = 1,
    DWCi_MOV_WH_CONNECTMODE_KS_PARENT = 2,
    DWCi_MOV_WH_CONNECTMODE_KS_CHILD = 3,
    DWCi_MOV_WH_CONNECTMODE_DS_PARENT = 4,
    DWCi_MOV_WH_CONNECTMODE_DS_CHILD = 5
} DWCi_MOV_WHConnectMode;

typedef enum DWCi_MOV_ParentState {
    MOV_PARENT_STATE_NONE = 0,
    MOV_PARENT_STATE_IDLE = 1,
    MOV_PARENT_STATE_MEASURE_CHANNEL = 2,
    MOV_PARENT_STATE_START_MULTIBOOT = 3,
    MOV_PARENT_STATE_WAIT_CHILD = 4,
    MOV_PARENT_STATE_CHILD_ENTERED = 5,
    MOV_PARENT_STATE_DOWNLOADING = 6,
    MOV_PARENT_STATE_CHILD_BOOTED = 7,
    MOV_PARENT_STATE_CONNECTING = 8,
    MOV_PARENT_STATE_CHILD_READY = 9,
    MOV_PARENT_STATE_SENDING = 10,
    MOV_PARENT_STATE_CHILD_DONE = 11,
    MOV_PARENT_STATE_COMPLETED = 12,
    MOV_PARENT_STATE_ENTRY_LOST = 13,
    MOV_PARENT_STATE_CANCEL_MULTIBOOT = 16,
    MOV_PARENT_STATE_CANCEL_WAIT = 17,
    MOV_PARENT_STATE_DOWNLOAD_LOST = 18,
    MOV_PARENT_STATE_CHILD_CANCELLED = 21,
    MOV_PARENT_STATE_CHILD_CANCELLED_END = 23,
    MOV_PARENT_STATE_CHILD_FAILED = 24,
    MOV_PARENT_STATE_CHILD_FAILED_END = 26,
    MOV_PARENT_STATE_CONNECTION_LOST = 27,
    MOV_PARENT_STATE_CONNECTION_LOST_END = 29,
    MOV_PARENT_STATE_ERROR = 31,
    MOV_PARENT_STATE_END = 32,
    MOV_PARENT_STATE_ENDED = 34
} DWCi_MOV_ParentState;

typedef enum DWCUtilScreen {
    DWC_UTIL_SCREEN_MAIN = 0,
    DWC_UTIL_SCREEN_SUB = 1
} DWCUtilScreen;

typedef enum DWCUtilFadeMode {
    DWC_UTIL_FADE_FROM_BLACK = 0,
    DWC_UTIL_FADE_TO_BLACK = 1,
    DWC_UTIL_FADE_FROM_WHITE = 2,
    DWC_UTIL_FADE_TO_WHITE = 3
} DWCUtilFadeMode;

typedef enum DWCUtilObjEffect {
    DWC_UTIL_OBJ_NORMAL = 0,
    DWC_UTIL_OBJ_AFFINE = 256,
    DWC_UTIL_OBJ_HIDDEN = 512,
    DWC_UTIL_OBJ_AFFINE_DOUBLE = 768
} DWCUtilObjEffect;

typedef enum DWCUtilWindow {
    DWC_UTIL_WINDOW_0 = 0,
    DWC_UTIL_WINDOW_1 = 1,
    DWC_UTIL_WINDOW_OBJ = 2,
    DWC_UTIL_WINDOW_OUTSIDE = 3
} DWCUtilWindow;

typedef enum DWCUtilTaskListId {
    DWC_UTIL_TASK_MAIN = 0,
    DWC_UTIL_TASK_VBLANK = 1
} DWCUtilTaskListId;

typedef void (*DWCUtilTaskFunc)(DWCUtilTask *task);

struct DWCUtilTask {
    /* 000 */ struct DWCUtilTask *prev;
    /* 004 */ struct DWCUtilTask *next;  /* sorted by priority, new tasks behind equal ones */
    /* 008 */ DWCUtilTaskFunc func;
    /* 00c */ void *arg;
    /* 010 */ u8 priority;
    /* 011 */ u8 isArgOwned;  /* 1 = arg is freed with the task; every caller passes 0 */
    /* 012 */ u8 pad_12[2];
};

struct DWCUtilCanvasSize {
    /* 000 */ u16 width;
    /* 002 */ u16 height;
};

struct DWCUtilInput {
    /* 000 */ u8 isLidClosed;  /* LCD power is off */
    /* 001 */ u8 touchFrames;  /* repeat counter */
    /* 002 */ u8 pad_2[2];
    /* 004 */ DWCUtilInputState *state;  /* 0x4 = data_021203ac */
    /* 008 */ u8 keyFrames[14];  /* repeat counters by key bit, = data_021203b0 */
};

struct DWCUtilIrqSaved {
    /* 000 */ OSIrqFunction vblankHandler;
    /* 004 */ u32 enableMask;  /* register 04000210 */
};

struct DWCUtilListNode {
    /* 000 */ struct DWCUtilListNode *prev;
    /* 004 */ struct DWCUtilListNode *next;
};

struct DWCUtilList {
    /* 000 */ DWCUtilListNode head;  /* prev = 0 */
    /* 008 */ DWCUtilListNode end;  /* next = 0 */
};

struct DWCUtilMessageBoxWork {
    /* 000 */ DWCUtilObject *frame;
    /* 004 */ DWCUtilObject *text;  /* sprites that show the canvas */
    /* 008 */ DWCUtilObject *buttons[2];
    /* 010 */ DWCUtilCanvas *canvas;  /* written as f8[2] in the sources */
    /* 014 */ DWCUtilTask *task;  /* running task */
    /* 018 */ u16 autoCloseTimer;  /* 0x18 frames, limit 120 */
    /* 01a */ s8 brightness;  /* 0 to -12, for G2_ChangeBlendBrightness */
    /* 01b */ s8 result;
    /* 01c */ u8 layout;  /* DWCUtilMessageBoxLayout */
    /* 01d */ u8 closeDelay;  /* 0x1d frames, limit 8 */
    /* 01e */ u8 dimsBackground;  /* argument c of _Open */
    /* 01f */ u8 pad_1f;
};

struct DWCUtilRomRange {
    /* 000 */ u32 offset;
    /* 004 */ u32 length;
};

struct DWCUtilStepBarState {
    /* 000 */ void *picture;  /* screen map file (600h bytes) until the vblank task has copied it */
    /* 004 */ DWCUtilStepBarWork *work;  /* 0x4 = data_02120370; NULL when closed */
};

struct DWCUtilStepBarWork {
    /* 000 */ DWCUtilObject *sprites[5];  /* 0x00 on the sub screen; 1 and 3 are the arrows */
    /* 014 */ DWCUtilTask *task;  /* running animation, 0 when the slide-in has ended */
    /* 018 */ u8 isClosing;  /* set by _Close, tested by _IsClosed */
    /* 019 */ u8 pad_19[3];
};

struct DWCUtilTaskList {
    /* 000 */ DWCUtilStack *freeTasks;
    /* 004 */ DWCUtilStack *deletedTasks;  /* filled by DeleteLater, emptied by Run */
    /* 008 */ DWCUtilList *list;
    /* 00c */ DWCUtilTask first;  /* priority 0; its next (+10) is the first task */
    /* 020 */ DWCUtilTask last;  /* priority 255 */
    /* 034 */ s32 capacity;  /* 128 or 32, kTaskCounts_util_task */
    /* 038 */ u8 isEnabled;
    /* 039 */ u8 pad_39[3];
    /* 03c */ DWCUtilTask *tasks;
};

typedef void (*DWCUtilUsbSearchCallback)(s32 event);

struct DWCUtilUsbSearchWork {
    /* 000 */ u8 wmBuffer[0xf00];  /* WM_Initialize */
    /* f00 */ u8 scanBuffer[0x400];
    /* 1300 */ DWCUtilUsbConnector connectors[16];
    /* 1370 */ DWCUtilUsbSearchCallback callback;  /* may be NULL */
    /* 1374 */ WMScanExParam scanParam;
    /* 13b8 */ u16 wmStatus[0x3e8];  /* WMStatus (7d0h bytes) filled by WM_ReadStatus; [0] state, 2 = WM_STATE_IDLE */
    /* 1b88 */ u64 startTick;  /* OS_GetTick at the start; 17f898h ticks later = 3 s */
    /* 1b90 */ DWCUtilTask *decideTask;  /* 0 when done */
    /* 1b94 */ volatile u8 endState;  /* 0 running, 1 Stop waits for WM_End, 2 ended */
    /* 1b95 */ u8 pendingEvent;  /* event kept while callback is NULL */
    /* 1b96 */ u8 isWatching;  /* 0 first phase (record), 1 second phase (watch) */
    /* 1b97 */ u8 pad_1b97[9];
};

struct DWCi_MOV_MBPWork {
    /* 000 */ u16 state;  /* 0x00000 */
    /* 002 */ u16 connectChildBmp;  /* 0x00002 bit = aid */
    /* 004 */ u16 requestChildBmp;  /* 0x00004 */
    /* 006 */ u16 entryChildBmp;  /* 0x00006 accepted, waits for the download */
    /* 008 */ u16 downloadChildBmp;  /* 0x00008 */
    /* 00a */ u16 bootableChildBmp;  /* 0x0000a */
    /* 00c */ u16 rebootChildBmp;  /* 0x0000c */
    /* 00e */ MBPChildInfo childInfo[1];  /* 0x0000e index aid - 1; there is room for one child only (DWCi_MOV_MBP_ParentStateCallback declares 15) */
    /* 02c */ u8 segmentBuffer[0x10000];  /* 0x0002c MB_ReadSegment */
    /* 1002c */ u8 pad_1002c[0x14];
    /* 10040 */ u8 mbWork[0xb100];  /* 0x10040 MB_Init */
    /* 1b140 */ void *mbWorkp;  /* 0x1b140 NULL when not in use */
    /* 1b144 */ void *segmentBufferp;  /* 0x1b144 NULL when not in use */
    /* 1b148 */ u8 pad_1b148[0x18];
};

struct DWCi_MOV_ParentParam {
    /* 000 */ const char *romFilePath;
    /* 004 */ u16 *gameName;
    /* 008 */ u16 *gameIntroduction;
    /* 00c */ const char *iconCharPath;
    /* 010 */ const char *iconPalettePath;
    /* 014 */ u32 ggid;
    /* 018 */ u8 language;  /* '1' to '8', DWCUtil_GetLanguageCode */
    /* 019 */ u8 pad_19[3];
};

struct MovPacket {
    /* 000 */ u16 command;
    /* 002 */ u16 blockIndex;  /* 0 to 35; data is block index % 16 */
    /* 004 */ u8 data[MOV_BLOCK_SIZE];  /* 0x4 with HELLO: data[0] = language character */
};

struct DWCi_MOV_ParentWork {
    /* 000 */ u8 sendBuffer[0x100];  /* 0x00000 MovPacket at the start */
    /* 100 */ MovPacket recvPackets[2];  /* 0x00100 by aid; cleared as 100h bytes */
    /* 188 */ u8 pad_188[0x78];
    /* 200 */ u16 blockIndex;  /* 0x00200 next block to send, wraps at 36 */
    /* 202 */ u16 lastSentCommand;  /* 0x00202 written BCh once, never read (tentative) */
    /* 204 */ u32 missCount;  /* 0x00204 +1 per step, +4 if the step failed; > 1e0h is a timeout */
    /* 208 */ u32 isReceived[16];  /* 0x00208 by aid; only 0 and 1 are ever written */
    /* 248 */ u8 unk_248[0x400];  /* not used in this segment */
    /* 648 */ u16 tgid;  /* 0x00648 */
    /* 64a */ u16 channel;  /* 0x0064a */
    /* 64c */ u8 savedSettings[0x400];  /* 0x0064c filled by DWCi_BACKUPlRead, not read again here */
    /* a4c */ u8 pad_a4c[4];
    /* a50 */ u8 firstBlock[MOV_BLOCK_SIZE];  /* 0x00a50 copy of the first block, not read again here */
    /* a90 */ u8 state;  /* 0x00a90 DWCi_MOV_ParentState */
    /* a91 */ u8 lastState;  /* 0x00a91 for the changed flag of GetState */
    /* a92 */ u8 language;  /* 0x00a92 */
    /* a93 */ u8 isChildReady;  /* 0x00a93 answer BDh received */
    /* a94 */ u32 answerCount;  /* 0x00a94 answers 10h; every second one advances blockIndex */
    /* a98 */ u32 entryFrames;  /* 0x00a98 frames in state 4; RequestEnd waits for 6 */
    /* a9c */ u32 waitFrames;  /* 0x00a9c */
    /* aa0 */ MBPChildInfo *childInfo[1];  /* 0x00aa0 index player number - 1 */
    /* aa4 */ const u8 *settings;  /* 0x00aa4 DWCUtilConfig_GetData(), 4 records of 100h */
    /* aa8 */ u8 pad_aa8[4];
    /* aac */ u8 idleRequest;  /* 0x00aac read in state 1: 1 start again, 2 end; 1 is never written here */
    /* aad */ u8 pad_aad[3];
    /* ab0 */ u8 *sendBufferp;  /* 0x00ab0 = sendBuffer */
    /* ab4 */ MBGameRegistry gameRegistry;  /* 0x00ab4 +14 ggid is at ac8, +18 maxPlayerNum at acc */
    /* af0 */ u8 pad_af0[0x10];
    /* b00 */ DWCi_MOV_MBPWork mbpWork;  /* 0x00b00 */
    /* 1bc60 */ DWCi_MOV_WHWork whWork;  /* 0x1bc60 */
};

struct UsbConnectorSsid {
    /* 000 */ char magic [8];  /* "NWCUSBAP", no terminator */
    /* 008 */ u8 unk_8;  /* sent as 0 */
    /* 009 */ u8 flags;  /* sent as 1; received: bit 0 = connector accepts this console */
    /* 00a */ u8 unk_a[2];
    /* 00c */ u16 userName[10];  /* nickname of the owner */
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kTaskCounts_util_task[];
extern DWCUtilTaskList *sLists_util_task;

void DWCUtilTask_Init(void);
void DWCUtilTask_Shutdown(void);
void DWCUtilTask_Run(s32 idx);
void DWCUtilTask_Add(s32 p0, s32 p1, s32 p2, s32 p3);
DWCUtilTask *DWCUtilTask_AddEx(s32 idx, void *fn, u32 arg, u8 prio, u8 flag);
void DWCUtilTask_SetFunction(u8 *p0, s32 p1);
void DWCUtilTask_DeleteLater(s32 p0, s32 p1);
void DWCUtilTask_Delete(void);
void DWCUtilTask_DeleteNow(s32 p0, u8 *p1);
void DWCUtilTask_SetEnabled(s32 p0, s32 p1);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_TASK_H */
