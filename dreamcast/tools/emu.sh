#!/bin/bash
# Run a disc image or ELF in Flycast, always with the built-in (HLE) BIOS and full framebuffer
# emulation, so the picture is what the Dreamcast would scan out of video memory.
#   emu.sh IMAGE [SCRIPT.lua]      FLYCAST=path to the emulator, EMU_HOME=settings directory
#   EMU_AUDIO=FILE  write the sound output (raw 16-bit stereo, 44.1 kHz) to FILE. The recorder takes one
#   block of 1024 samples every EMU_AUDIO_DELAY ms (default 30, slower than real time) and the emulator
#   waits for it, so nothing is lost on a busy machine; if it is late all the same, a block of zeros appears.
# EMU_LANGUAGE (0 Japanese, 1 English, 2 German, 3 French, 4 Spanish, 5 Italian), EMU_CABLE (0 VGA,
# 2 RGB, 3 TV), EMU_BROADCAST (0 NTSC, 1 PAL) and EMU_PORTS="PAD:SLOT1:SLOT2 ..." for the ports from the
# first one (0 = pad, 1 = VMU, 3 = rumble, 10 = nothing) choose another console.
set -e
FLYCAST=${FLYCAST:-/home/user/flyinghead/flycast/build/flycast}
H=${EMU_HOME:-build/dc/emu}
mkdir -p "$H/config/flycast" "$H/data/flycast"
[ -n "$2" ] && cp "$2" "$H/config/flycast/flycast.lua" || rm -f "$H/config/flycast/flycast.lua"
PORTS= N=1
for p in ${EMU_PORTS:-0:1:3 0:1:10}; do
    IFS=: read -r pad one two <<< "$p"
    PORTS+="device$N = $pad"$'\n'"device$N.1 = $one"$'\n'"device$N.2 = $two"$'\n'
    N=$((N + 1))
done
cat > "$H/config/flycast/emu.cfg" <<C
[config]
UseReios = yes
rend.EmulateFramebuffer = yes
rend.Resolution = 480
rend.ThreadedRendering = no
rend.vsync = no
Dreamcast.Cable = ${EMU_CABLE:-0}
Dreamcast.Broadcast = ${EMU_BROADCAST:-0}
Dreamcast.Region = 2
Dreamcast.Language = ${EMU_LANGUAGE:-1}
Debug.SerialConsoleEnabled = yes
FastGDRomLoad = no
Debug.GDBEnabled = ${EMU_GDB:+yes}
Debug.GDBPort = ${EMU_GDB:-3263}
[log]
SH4 = no
Verbosity = 3
[input]
$PORTS[window]
width = 640
height = 480
C
export XDG_CONFIG_HOME=$(realpath "$H/config") XDG_DATA_HOME=$(realpath "$H/data")
[ -n "$EMU_AUDIO" ] && export SDL_AUDIODRIVER=disk SDL_DISKAUDIOFILE=$(realpath -m "$EMU_AUDIO") SDL_DISKAUDIODELAY=${EMU_AUDIO_DELAY:-30}
export SDL_AUDIODRIVER=${SDL_AUDIODRIVER:-dummy} LIBGL_ALWAYS_SOFTWARE=1
exec xvfb-run -a -s "-screen 0 640x480x24" stdbuf -oL "$FLYCAST" "$1"
