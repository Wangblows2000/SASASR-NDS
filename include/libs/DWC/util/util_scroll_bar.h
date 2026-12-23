#ifndef LIBS_DWC_UTIL_UTIL_SCROLL_BAR_H
#define LIBS_DWC_UTIL_UTIL_SCROLL_BAR_H

#include <nitro/types.h>
#include "base.h"
#include "libs/DWC/util/util_config.h"

typedef struct AossWepSettings AossWepSettings;
typedef struct DWCUtilApSetting DWCUtilApSetting;
typedef struct DWCUtilBgWork DWCUtilBgWork;
typedef struct DWCUtilConfigWork DWCUtilConfigWork;
typedef struct DWCUtilEditedSetting DWCUtilEditedSetting;
typedef struct DWCUtilScreenBuffer DWCUtilScreenBuffer;
typedef struct DWCUtilScrollBar DWCUtilScrollBar;
typedef struct Rect16 Rect16;
typedef struct TouchPos TouchPos;
typedef struct WMOtherElement WMOtherElement;
typedef struct WMOtherElements WMOtherElements;

#define ELEMENT_ID_RSN    0x30
#define ELEMENT_ID_VENDOR 0xdd     /* WPA when the body starts with 00 50 f2 01 */

typedef enum DWCUtilTestKind {
    TEST_KIND_EDITED = 0,
    TEST_KIND_SAVED = 1,
    TEST_KIND_USB = 2
} DWCUtilTestKind;

typedef enum DWCUtilSe {
    SE_DECIDE = 6,
    SE_CANCEL = 7,
    SE_CURSOR = 8,
    SE_NOT_ALLOWED = 9,
    SE_WAIT_USB = 11,
    SE_WAIT_CONNECT = 12,
    SE_USB_DONE = 16,
    SE_CONNECT_OK = 17,
    SE_FAILED = 18,
    SE_SCROLL_DRAG = 22
} DWCUtilSe;

typedef enum DWCUtilMethod {
    METHOD_SEARCH = 0,
    METHOD_AOSS = 1,
    METHOD_RAKURAKU = 2,
    METHOD_MANUAL = 3
} DWCUtilMethod;

typedef enum DWCUtilUsbConnectResult {
    USB_CONNECT_WAITING = 0,
    USB_CONNECT_REGISTERED = 1,
    USB_CONNECT_CANCELLED = 2,
    USB_CONNECT_NOT_FOUND = 3
} DWCUtilUsbConnectResult;

typedef enum DWCUtilUsbSearchResult {
    USB_SEARCH_NOT_FOUND = 0,
    USB_SEARCH_REGISTERED = 1,
    USB_SEARCH_OTHER_CONNECTOR = 2,
    USB_SEARCH_ERROR = 3
} DWCUtilUsbSearchResult;

typedef enum DWCUtilScrollBarState {
    SCROLL_BAR_IDLE = 0,
    SCROLL_BAR_DRAG = 1,
    SCROLL_BAR_UP = 2,
    SCROLL_BAR_DOWN = 3
} DWCUtilScrollBarState;

typedef enum DWCUtilScrollBarEvent {
    SCROLL_BAR_EVENT_NONE = 0,
    SCROLL_BAR_EVENT_GRABBED = 1,
    SCROLL_BAR_EVENT_DRAGGED = 2,
    SCROLL_BAR_EVENT_DROPPED = 3,
    SCROLL_BAR_EVENT_UP = 4,
    SCROLL_BAR_EVENT_UP_END = 5,
    SCROLL_BAR_EVENT_DOWN = 6,
    SCROLL_BAR_EVENT_DOWN_END = 7
} DWCUtilScrollBarEvent;

typedef enum DWCUtilScrollBarPart {
    SCROLL_BAR_PART_NONE = 0,
    SCROLL_BAR_PART_KNOB = 1,
    SCROLL_BAR_PART_UP = 2,
    SCROLL_BAR_PART_DOWN = 3,
    SCROLL_BAR_PART_TRACK = 4
} DWCUtilScrollBarPart;

typedef enum DWCUtilApSecurity {
    AP_SECURITY_OPEN = 0,
    AP_SECURITY_WEP = 1,
    AP_SECURITY_UNSUPPORTED = 2
} DWCUtilApSecurity;

typedef enum DWCUtilApStatus {
    AP_STATUS_NORMAL = 0,
    AP_STATUS_AOSS = 1,
    AP_STATUS_RAKURAKU = 2,
    AP_STATUS_EMPTY = 255
} DWCUtilApStatus;

typedef enum DWCUtilWepMode {
    WEP_NONE = 0,
    WEP_40BIT = 1,
    WEP_104BIT = 2,
    WEP_128BIT = 3
} DWCUtilWepMode;

typedef int DWCUtilDirection;

struct AossWepSettings {
    /* 000 */ u8 wep64Key[4][6];
    /* 018 */ u8 wep64Ssid[0x21];
    /* 039 */ u8 wep128Key[4][0xe];
    /* 071 */ u8 wep128Ssid[0x21];
};

struct DWCUtilBgWork {
    /* 000 */ DWCUtilScreenBuffer *screenBuffer;
    /* 004 */ const void *paletteSrc;
    /* 008 */ void *paletteDst;  /* 05000000 + row * 20h */
};

struct DWCUtilEditedSetting {
    /* 000 */ u8 setting[0xf0];  /* first f0h bytes of DWCUtilApSetting */
    /* 0f0 */ u8 netmask[4];  /* netmaskBits as address */
    /* 0f4 */ u8 slotIndex;  /* slot the copy came from; + 1 is the connection number on the screen */
    /* 0f5 */ u8 isAutoIp;
    /* 0f6 */ u8 isAutoDns;
    /* 0f7 */ u8 pad_f7;
};

struct DWCUtilConfigWork {
    /* 000 */ DWCUtilApSetting slots[4];  /* image of the 400h-byte settings area; the three connections and slot 3 */
    /* 400 */ DWCUtilEditedSetting edited;
    /* 4f8 */ u16 crcTable[0x100];
};

struct DWCUtilScreenBuffer {
    /* 000 */ void *task;  /* VBlank task DWCUtilBg_UploadScreen */
    /* 004 */ u16 tiles[24][32];  /* screen data of main BG2 */
    /* 604 */ u8 isUploadRequested;
    /* 605 */ u8 pad_605[3];
};

struct TouchPos {
    /* 000 */ u16 x;  /* 2 */
    /* 002 */ u16 y;
};

struct DWCUtilScrollBar {
    /* 000 */ void *knob;  /* OAM object from DWCUtilCell_CreateObj */
    /* 004 */ u32 unk_4;  /* not used */
    /* 008 */ u32 unk_8;  /* not used */
    /* 00c */ void *task;  /* main queue, priority 80h */
    /* 010 */ u16 x;  /* left edge; the bar is 12 wide */
    /* 012 */ u16 y;  /* top of the track; the arrows are 13 high above and below it */
    /* 014 */ TouchPos grabPos;  /* touch at the start of the drag */
    /* 018 */ u8 grabPosition;  /* knob position at the start of the drag */
    /* 019 */ u8 length;  /* track length, 55h in both users */
    /* 01a */ u8 position;  /* 0 to length - knob height */
    /* 01b */ u8 kind;  /* 0 = nothing to scroll, 1, 2; index of the two tables */
    /* 01c */ u8 state;  /* DWCUtilScrollBarState */
    /* 01d */ u8 event;  /* DWCUtilScrollBarEvent, rewritten each frame */
    /* 01e */ u8 isDisabled;  /* blocks new input in the idle state only */
    /* 01f */ u8 pad_1f;
};

struct Rect16 {
    /* 000 */ u16 left;
    /* 002 */ u16 top;
    /* 004 */ u16 right;
    /* 006 */ u16 bottom;
};

struct WMOtherElement {
    /* 000 */ u8 pad_0[0x1];
    /* 001 */ u8 id;  /* 0 */
    /* 002 */ u8 length;
    /* 003 */ u8 pad_3[0x1];
    /* 004 */ u8 pad_2[2];
    /* 006 */ u8 pad_6[0x2];
    /* 008 */ const u8 *body;
};

struct WMOtherElements {
    /* 000 */ u8 count;
    /* 001 */ u8 pad_1[3];
    /* 004 */ WMOtherElement element[16];
};

typedef void (*DWCUtilStateFn)(void);

#ifdef __cplusplus
extern "C" {
#endif

extern u8 kKnobCells_util_scroll_bar[];
extern u8 kKnobHeights_util_scroll_bar[];
extern DWCUtilScrollBar *sScrollBar_util_scroll_bar;

void DWCUtilScrollBar_Create(u8 a, u8 b, void *c, s32 d, s32 e);
void DWCUtilScrollBar_Destroy(void);
s32 DWCUtilScrollBar_GetPosition(void);
s32 DWCUtilScrollBar_GetEvent(void);
void DWCUtilScrollBar_SetPosition(void);
void DWCUtilScrollBar_Enable(void);
void DWCUtilScrollBar_Disable(void);
void DWCUtilScrollBar_Update(void);
void DWCUtilScrollBar_UpdateDrag(void);
void DWCUtilScrollBar_UpdateDragSound(s32 v);
void DWCUtilScrollBar_PressArrow(s32 p0);
void DWCUtilScrollBar_JumpToTouch(void);
s32 DWCUtilScrollBar_GetTouchedPart(void);
s32 DWCUtilScrollBar_GetHeldArrow(void);
void DWCUtilScrollBar_GetPartRect(s32 sel, Rect16 *r);
void DWCUtilScrollBar_PlaceKnob(s32 p0);

#ifdef __cplusplus
}
#endif

#endif /* LIBS_DWC_UTIL_UTIL_SCROLL_BAR_H */
