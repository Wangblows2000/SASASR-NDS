/* Messages of the platform on top of the picture (notice.c), in the game's own message box, font and
 * language. Texts: notice_text.c. */
#ifndef DC_NOTICE_H
#define DC_NOTICE_H

#include "dc_platform.h"

typedef enum {
    NOTICE_NONE,
    NOTICE_NO_VMU,              /* start without a memory card */
    NOTICE_FULL,                /* numbers: blocks needed, blocks free */
    NOTICE_DAMAGED,             /* question: replace it? */
    NOTICE_OTHER_SAVE,          /* question: restart with it? */
    NOTICE_WRITE_ERROR,
    NOTICE_UNFORMATTED,
    NOTICE_REMOVED,             /* the card is gone and there is something to save */
    NOTICE_NOT_SAVED,           /* during a race, before one of the boxes above */
    NOTICE_SAVED,               /* the end of one of the problems above */
    NOTICE_SAVING,
    NOTICE_PAD,                 /* number: player */
    NOTICE_PAD_BACK,
    NOTICE_DISC_OPEN,
    NOTICE_DISC_ERROR,
    NOTICE_COUNT
} NoticeId;

/* What the last line of a box offers */
enum { NOTICE_BUTTONS_NONE, NOTICE_BUTTONS_OK, NOTICE_BUTTONS_YES_NO };

typedef struct {
    u8 buttons;
    bool small;                 /* one or two lines at the lower edge, without the title row */
    const char *text[5];        /* English, French, German, Italian, Spanish; UTF-8 */
} NoticeText;
extern const NoticeText kNoticeText[NOTICE_COUNT];
enum { NOTICE_WORD_TITLE, NOTICE_WORD_OK, NOTICE_WORD_YES, NOTICE_WORD_NO, NOTICE_WORD_COUNT };
extern const char *const kNoticeWord[NOTICE_WORD_COUNT][5];

void notice_init(void);         /* loads font and box; after the file system is ready */
void notice_at_start(void);     /* messages about the memory card, before the game starts */
void notice_draw(void);         /* last polygons of every picture */
void notice_frame(void);        /* once per frame in the main thread, after input_poll; may hold the game */

#endif /* DC_NOTICE_H */
