#ifndef ENGINE_MOVIE_MOVIE_H
#define ENGINE_MOVIE_MOVIE_H

#include <nitro/types.h>
#include "base.h"

typedef struct BgScreen BgScreen;
typedef struct Movie Movie;
typedef struct ScreenFade ScreenFade;

#define MOVIE_FRAME_BUFFERS   6         /* decoder frame buffers, also the frames decoded before playback starts */
#define MOVIE_FADE_FRAMES     30        /* fade-out length at the end and after a skip */

struct Movie {
    /* 000 */ u8 unk_0;  /* second argument of Movie_Play (1); never read */
    /* 001 */ u8 unk_1;  /* cleared; if it were set, frames are decoded but not shown and skip is off */
    /* 002 */ u8 pad_2[0x2];
    /* 004 */ s16 *audioBuffer;  /* ring of audioBlockCount blocks, PCM16 mono */
    /* 008 */ s32 skipFramesLeft;  /* counts down from 30 after a skip; playback ends at 0 */
    /* 00c */ vs32 isFrameShown;  /* 0 = a finished frame waits for VBlank, 1 = shown */
    /* 010 */ s32 frontBuffer;  /* 0: next shown is VRAM B (06820000), 1: VRAM A (06800000); toggled in VBlank */
    /* 014 */ BgScreen *logoScreen;  /* title logo on the sub screen */
    /* 018 */ vs32 isFrameDue;  /* set by the frame alarm */
    /* 01c */ u32 audioBlockCount;  /* 7 * (audio blocks per video frame + 1) */
    /* 020 */ u32 audioWritePos;  /* in samples */
    /* 024 */ vu64 audioBlocksPlayed;  /* counted by the sound alarm */
    /* 02c */ u64 audioBlocksDecoded;
};

#ifdef __cplusplus
extern "C" {
#endif

extern u8 data_02107f50[];
extern char data_02107f64[];
extern char data_02107f74[];
extern ScreenFade *gScreenFade;
extern Movie sMovie;
extern u8 sMovieAlarm[];

void *Movie_Alloc(u32 p0);
void Movie_Free(void *p0);
void Movie_PlayIntro(void);
void Movie_Play(void *arg, u8 mode);
void Movie_RunPlayback(const char *path);
void Movie_OnAudioBlockPlayed(void);
void Movie_VBlankHandler(void);
void Movie_OnFrameTimer(void);

#ifdef __cplusplus
}
#endif

#endif /* ENGINE_MOVIE_MOVIE_H */
