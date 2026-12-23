#include <nitro/types.h>

typedef struct {
    u8 pad[0x24];
    u64 cnt;
} UnkStruct_021151f0;

extern UnkStruct_021151f0 sMovie;

#pragma thumb on
void Movie_OnAudioBlockPlayed(void)
{
    sMovie.cnt++;
}
#pragma thumb reset
