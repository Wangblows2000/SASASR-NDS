/* Movie player (dreamcast/platform/movie.c), used by src/engine/Movie. */
#ifndef DC_MOVIE_H
#define DC_MOVIE_H

#include <nitro/types.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Opens a movie by its original name ("Movie/DSintro.mods") and fills the buffer. Returns the number
 * of pictures, 0 when the movie cannot be played. The main engine must show the 3D picture only
 * (display mode 2 with bank C), so that the screen fade of the game lies above the movie. */
s32 dc_movie_open(const char *path);

/* One screen frame: draws the picture that belongs to the sound heard now and calls
 * OS_WaitVBlankIntr. Returns the number of that picture, or -1 after the end of the last one. */
s32 dc_movie_frame(void);

void dc_movie_close(void);

/* Directory with the converted game files; "/cd/data". */
extern const char *dc_movie_dir;

/* For tests: since dc_movie_open. */
typedef struct DcMovieStats {
    u32 vblanks, shown, dropped;    /* dropped: pictures that were never drawn */
    u32 waits;                      /* times the disc was too slow and the movie stopped */
    s32 maxDrift;                   /* largest difference between sound and picture clock, microseconds */
    u32 minBuffered;                /* fewest pictures in memory before the end of the file */
} DcMovieStats;
extern DcMovieStats dc_movie_stats;

#ifdef __cplusplus
}
#endif
#endif /* DC_MOVIE_H */
