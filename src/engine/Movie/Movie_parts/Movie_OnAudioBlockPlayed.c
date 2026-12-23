#include <nitro/types.h>
#include "base.h"

typedef struct UnkStruct_021151f0_Movie_OnAudioBlockPlayed UnkStruct_021151f0_Movie_OnAudioBlockPlayed;

struct UnkStruct_021151f0_Movie_OnAudioBlockPlayed {
    u8 pad[0x24];
    u64 cnt;
};

extern UnkStruct_021151f0_Movie_OnAudioBlockPlayed sMovie;

#pragma thumb on
void Movie_OnAudioBlockPlayed(void)
{
    sMovie.cnt++;
}
#pragma thumb reset
