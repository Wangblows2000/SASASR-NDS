# Music of the Dreamcast port

The DS plays its music from note data. The port plays recordings of the same notes: the converter
performs every sequence of the user's own ROM on the PC, at 44.1 kHz stereo, and the Dreamcast
streams the result from the disc as AICA 4-bit ADPCM.

    python3 dreamcast/tools/convert_audio.py            # all cues that are missing or out of date
    python3 dreamcast/tools/convert_audio.py --only seq07 --force --wav /tmp/listen

It needs Python 3 with numpy, a C compiler and the extracted ROM in `extract/eur/files`. It writes
`build/dc/disc/data/music/*.dcs` (190 MB) and the measurements in `build/dc/music.json`, both outside git.
`--wav` also writes what the Dreamcast will play, with ten seconds after the jump back.

## What the converter keeps

Tempo, envelopes, vibrato and other LFO effects, sweep and portamento, pan, voice limits and loop
points follow the DS sound driver. Two things differ on purpose: samples are interpolated (the DS
repeats them, which adds hiss), and a note starts at its exact time (the DS starts it at its next
5.2 ms step). The voices are limited to DS channels 0-7 because the game keeps 8-15 for effects.

The game never changes the tempo or pitch of the music, also not in the last lap.

A loop jumps back without a gap. The file loops a little later than the notes, so that the echo of
the first pass is not repeated, and the converter searches an ending after which the ADPCM decoder
is in the very state it had at the loop start. It checks this with a decoder for every file.

Five sequences (seq19, seq28, seq30, seq31, seq32) set a volume or pan late in the loop that stays in
force when the loop begins again, so the DS plays their first pass a little differently from all later
ones. Their files hold both passes and loop over the second.

The ADPCM encoder tries 16 paths at a time and shapes the noise: it takes noise out of the band from
8 to 16 kHz, where the music is soft, and leaves more in the bass, where the music covers it.

## Sequences

Length is the end of the first pass. After it the music continues at the loop start, for ever.
Every race course has three songs; the game picks one at random from those bought in the shop.
Only two front-end scripts pass a number of their own: the cup result (31) and the jukebox (its list of
songs). All other menus, the mission menu too, use 30.
Peak 1.0 is full scale of the DS (louder peaks clip there); level is the loudness in LUFS.

| Cue | Name | Used for | Length | Loop start | Loop end | Peak | Level |
|---|---|---|---|---|---|---|---|
| seq00 | missionmode | Not requested by the game (the mission menu keeps 30) | 1:02.965 | 0:00.000 | 1:02.965 | 1.74 | -14.3 |
| seq01 | seasidehill | Race on Seaside Hill, song 1, the only one in linked play | 2:24.408 | 0:12.378 | 2:24.408 | 2.03 | -8.4 |
| seq02 | networkmode | Not requested by the game | 1:09.136 | 0:00.000 | 1:09.136 | 1.08 | -14.6 |
| seq03 | billy_volcanicorchestra | Race on Billy Hatcher, song 2 | 1:46.691 | 0:00.000 | 1:46.691 | 1.45 | -10.8 |
| seq04 | billy_jackinthebox | Race on Billy Hatcher, song 3 | 2:25.405 | 0:00.000 | 2:25.405 | 1.51 | -10.4 |
| seq05 | billy_xylophone | Race on Billy Hatcher, song 1, the only one in linked play | 1:06.222 | 0:00.000 | 1:06.222 | 1.51 | -11.8 |
| seq06 | casinopark_stage5 | Race on Casino Park, song 1, the only one in linked play | 1:34.008 | 0:00.000 | 1:34.008 | 1.50 | -12.3 |
| seq07 | seasidehill_sunshine | Race on Seaside Hill, song 2 | 3:04.542 | 0:00.000 | 3:04.542 | 1.70 | -9.4 |
| seq08 | casinopark_supersonic_racing | Race on Casino Park, song 2 | 2:54.585 | 0:00.000 | 2:54.585 | 1.89 | -9.1 |
| seq09 | seasidehill_windyriply | Race on Seaside Hill, song 3 | 3:04.931 | 0:07.113 | 3:04.931 | 1.49 | -10.1 |
| seq10 | hotd_themofmagician | Race on House of the Dead, song 1, the only one in linked play | 1:18.922 | 0:06.577 | 1:18.922 | 1.93 | -11.0 |
| seq11 | hotd_hopewithout | Race on House of the Dead, song 2 | 3:10.729 | 0:13.154 | 3:10.729 | 1.61 | -10.5 |
| seq12 | hotd_restoration | Race on House of the Dead, song 3 | 1:47.545 | 0:11.523 | 1:47.545 | 1.45 | -11.9 |
| seq13 | smb_monkey_race1 | Race on Super Monkey Ball, song 3 | 1:42.881 | 0:00.000 | 1:42.881 | 1.46 | -9.8 |
| seq14 | smb_ultra_heaven | Race on Super Monkey Ball, song 2 | 2:03.610 | 0:08.957 | 2:03.610 | 1.76 | -9.5 |
| seq15 | smb_monkey_island | Race on Super Monkey Ball, song 1, the only one in linked play | 1:21.793 | 0:01.258 | 1:21.793 | 1.64 | -9.4 |
| seq16 | casinopark_be_cool | Race on Casino Park, song 3 | 1:57.763 | 0:00.000 | 1:57.763 | 1.54 | -9.5 |
| seq17 | ff_finalfortress | Race on Final Fortress, song 1, the only one in linked play | 2:19.066 | 0:00.000 | 2:19.066 | 1.58 | -10.1 |
| seq18 | ff_cuth | Race on Final Fortress, song 2 | 2:50.494 | 0:13.639 | 2:50.494 | 1.69 | -9.5 |
| seq19 | ff_eggman | Race on Final Fortress, song 3 | 2:47.149 | 0:00.000 | 2:47.149 | 1.89 | -9.2 |
| seq20 | samba_carnival | Race on Samba de Amigo, song 1, the only one in linked play | 1:58.181 | 0:01.847 | 1:58.181 | 1.49 | -10.2 |
| seq21 | samba_loserace | Race on Samba de Amigo, song 2 | 1:29.777 | 0:00.000 | 1:29.777 | 1.26 | -11.5 |
| seq22 | samba_raceintro | Race on Samba de Amigo, song 3 | 1:22.778 | 0:00.000 | 1:22.778 | 1.41 | -10.7 |
| seq23 | jsr_funkydealer | Race on Jet Set Radio, song 2 | 1:41.494 | 0:00.000 | 1:41.494 | 1.85 | -9.4 |
| seq24 | jsr_concept_of_love | Race on Jet Set Radio, song 1, the only one in linked play | 1:45.390 | 0:00.000 | 1:45.390 | 1.73 | -8.5 |
| seq25 | jsr_butterfly | Race on Jet Set Radio, song 3 | 2:21.615 | 0:00.000 | 2:21.615 | 1.67 | -11.0 |
| seq26 | jsr_raceintro | Not referenced by the game code | 0:15.886 | 0:00.000 | 0:15.886 | 1.50 | -10.3 |
| seq27 | jsr_loserace | Not referenced by the game code | 0:09.602 | 0:00.000 | 0:09.602 | 1.06 | -12.8 |
| seq28 | win | Results after a win or a passed mission | 0:38.470 | 0:01.539 | 0:38.470 | 1.70 | -8.9 |
| seq29 | lose | Results after a loss or a failed mission | 0:16.004 | 0:01.778 | 0:16.004 | 1.40 | -11.1 |
| seq30 | menu | Menus | 1:26.270 | 0:11.253 | 1:26.270 | 1.70 | -11.3 |
| seq31 | podium | Cup result, places 1 to 3 (script) | 0:35.564 | 0:07.113 | 0:35.564 | 1.55 | -8.4 |
| seq32 | replay | Not requested by the game | 0:15.458 | 0:00.909 | 0:15.458 | 1.10 | -15.3 |
| seq33 | credits | Not requested by the game (the credits use the stream "credits") | 0:58.195 | 0:00.000 | 0:58.195 | 1.24 | -12.7 |
| seq34 | raceintro | Course fly-by before the race | 0:32.884 | 0:06.577 | 0:32.884 | 1.52 | -9.0 |

Source of all: `Audio/ssr.sdat`. The game plays music at volume 70 of 127, the course fly-by (seq34) at
100. After a pause it comes back at 35 and then at 70. During a pause the volume is 0 and the tempo 1/256; during
an all-star move the volume is 0 and the music runs on. The port keeps a headroom of 0.75 for all sounds.

## Streamed cues

These are recordings in the ROM, 8-bit stereo. The port keeps the samples as they are. They end once;
if the game wants them longer, it starts them again. The race music is silent meanwhile and comes back
after the all-star move.

There is one stream for all racers: a second all-star move replaces the cue of the first. If two moves end
within the fade-out of 80 frames, the DS game leaves the race music silent for the rest of the race. The port
keeps this in single player; in split screen only the racer who started the stream ends it, so the music returns.

| Cue | Used for | Length | Rate | Level |
|---|---|---|---|---|
| aiai | All-star move of AiAi | 0:15.000 | 22767 Hz | -9.7 |
| alexkidd | All-star move of Alex Kidd | 0:20.000 | 22767 Hz | -12.6 |
| amigo | All-star move of Amigo | 0:15.000 | 22767 Hz | -13.4 |
| amy | All-star move of Amy | 0:20.000 | 22767 Hz | -11.1 |
| beat | All-star move of Beat | 0:14.997 | 22767 Hz | -9.5 |
| big | All-star move of Big | 0:15.011 | 22767 Hz | -13.3 |
| billy | All-star move of Billy Hatcher | 0:15.000 | 22767 Hz | -12.1 |
| bonanza | All-star move of Bonanza Bros. | 0:15.000 | 22767 Hz | -10.4 |
| chuchu | All-star move of ChuChus | 0:15.000 | 22767 Hz | -14.6 |
| credits | Credits (sounder "Credits" of global.xml) | 8:30.162 | 16364 Hz | -8.4 |
| ctaxi | All-star move of B.D. Joe (Crazy Taxi) | 0:15.000 | 22767 Hz | -8.1 |
| eggman | All-star move of Dr. Eggman | 0:15.000 | 22767 Hz | -13.5 |
| hotd | All-star move of Zobio and Zobiko | 0:15.000 | 22767 Hz | -14.6 |
| knuckles | All-star move of Knuckles | 0:15.000 | 22767 Hz | -11.6 |
| opaopa | All-star move of Opa-Opa | 0:15.011 | 22767 Hz | -13.2 |
| ryo | All-star move of Ryo | 0:15.000 | 22767 Hz | -14.5 |
| shadow | All-star move of Shadow | 0:15.000 | 22767 Hz | -8.8 |
| sonic | All-star move of Sonic | 0:15.000 | 22767 Hz | -7.8 |
| tails | All-star move of Tails | 0:15.000 | 22767 Hz | -11.9 |
| ulala | All-star move of Ulala | 0:15.000 | 22767 Hz | -12.0 |
| virtua | All-star move of Jacky and Akira | 0:15.000 | 22767 Hz | -13.4 |

Source: `Audio/wav/AllStar/NAME.dss` and `Audio/wav/credits.dss`.

## Using other recordings

Put your files (WAV, FLAC, OGG and others that ffmpeg reads) in a directory. A file is used for a
cue if it is named after it: `seq07.flac` or `seasidehill_sunshine.flac`, `sonic.wav`. Then:

    python3 dreamcast/tools/convert_audio.py --replace my_music --map my_music/map.ini

The converter cuts the silence at the start, sets the loudness of the original cue, and looks for the
place where the recording repeats, near the length of the original loop. It prints the loop it found
and how similar both places are; below 0.5 listen to the result (`--wav`) or give the times yourself.
A streamed cue has no loop and is cut to the original length, with a half-second fade.

The map is optional. All entries except `file` are too; times are in the recording, in seconds or m:ss.

    [seq07]
    file = sunshine_live.flac
    start = 0:01.2
    end = 3:40
    loop_start = 0:12.480
    loop_end = 3:21.115
    gain_db = -1.5

Cues without a recording keep the version from the ROM, and a replaced cue stays replaced in later
runs. To get the original back: `--only seq07 --force`.

## File format

Little-endian header of 2048 bytes: "DCS1", u8 codec (0 ADPCM, 1 signed PCM8), u8 channels (2), u16
rate, u32 samples per channel, u32 loop start, u32 loop end (0: no loop), u32 gain (16.16), u32 data
offset. Data: 32 bytes left, 32 bytes right, in turn. Loop points are multiples of 64 samples and the
loop start is on a disc sector. The files are normalised to 0.89 of full scale; the gain restores the level.
