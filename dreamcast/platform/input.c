/* Controllers and Jump Pack.
 *
 * Buttons by position on the pad: DS A = Dreamcast B, DS B = A, DS X = Y, DS Y = X.
 * Triggers = DS L and R, Start = Start, Select = both triggers and Start together.
 * The stick also works as the D-pad.
 *
 * Players own ports: the first controller in port order is player 1, the next one player 2. A player
 * whose controller is unplugged gets the next one that is plugged in, in whatever port; the other
 * player keeps his. */
#include "dc_platform.h"

#define PLAYERS 2

enum {
    KEY_A = 0x001, KEY_B = 0x002, KEY_SELECT = 0x004, KEY_START = 0x008, KEY_RIGHT = 0x010,
    KEY_LEFT = 0x020, KEY_UP = 0x040, KEY_DOWN = 0x080, KEY_R = 0x100, KEY_L = 0x200,
    KEY_X = 0x400, KEY_Y = 0x800,
};

/* Two thresholds each, so that a value near the limit does not flicker. */
#define TRIGGER_ON 60
#define TRIGGER_OFF 35
#define STICK_ON 48
#define STICK_OFF 32
#define STICK_DEAD 12

typedef struct {
    u16 keys;
    s8 x, y;                                    /* stick, dead zone removed, right and down positive */
    bool selectHeld;
} PadState;

void VIB_StopPulse(void);
static PadState sPad[PLAYERS];
static s8 sPort[PLAYERS] = { -1, -1 };
static u16 sPressed[PLAYERS];                   /* went down in this frame */
static u16 sBlocked[PLAYERS];                   /* not for the game until released */
static bool sHold;
static bool sResetChord, sResetWanted;

static maple_device_t *controller_in(int port)
{
    maple_device_t *dev = port >= 0 ? maple_enum_dev(port, 0) : NULL;
    return dev != NULL && (dev->info.functions & MAPLE_FUNC_CONTROLLER) ? dev : NULL;
}

maple_device_t *input_pad(int player) { return player >= 0 && player < PLAYERS ? controller_in(sPort[player]) : NULL; }
bool input_connected(int player) { return input_pad(player) != NULL; }

int LocalSession_IsActive(void) __attribute__((weak));

static void assign_ports(void)
{
    for (int port = 0; port < MAPLE_PORT_COUNT; port++) {
        if (controller_in(port) == NULL || port == sPort[0] || port == sPort[1]) continue;
        for (int i = 0; i < PLAYERS; i++) {
            if (input_connected(i)) continue;
            sPort[i] = (s8)port;
            break;
        }
    }
    /* A single player goes on with the only controller. */
    if (!input_connected(0) && input_connected(1) && !(LocalSession_IsActive != NULL && LocalSession_IsActive())) {
        sPort[0] = sPort[1];
        sPort[1] = -1;
    }
}

static bool above(bool was, int value, int on, int off) { return value >= (was ? off : on); }

static s8 without_dead_zone(int v)
{
    int a = v < 0 ? -v : v;
    if (a <= STICK_DEAD) return 0;
    a = (a - STICK_DEAD) * 127 / (127 - STICK_DEAD);
    if (a > 127) a = 127;
    return (s8)(v < 0 ? -a : a);
}

static void read_pad(PadState *p, const cont_state_t *c)
{
    static const struct { u32 button; u16 key; } kMap[] = {
        { CONT_B, KEY_A }, { CONT_A, KEY_B }, { CONT_Y, KEY_X }, { CONT_X, KEY_Y },
        { CONT_START, KEY_START }, { CONT_DPAD_UP, KEY_UP }, { CONT_DPAD_DOWN, KEY_DOWN },
        { CONT_DPAD_LEFT, KEY_LEFT }, { CONT_DPAD_RIGHT, KEY_RIGHT },
    };
    u16 was = p->keys, keys = 0;
    for (size_t i = 0; i < sizeof kMap / sizeof kMap[0]; i++) {
        if (c->buttons & kMap[i].button) keys |= kMap[i].key;
    }
    if (above(p->selectHeld || (was & KEY_L), c->ltrig, TRIGGER_ON, TRIGGER_OFF)) keys |= KEY_L;
    if (above(p->selectHeld || (was & KEY_R), c->rtrig, TRIGGER_ON, TRIGGER_OFF)) keys |= KEY_R;
    if (above(was & KEY_LEFT, -c->joyx, STICK_ON, STICK_OFF)) keys |= KEY_LEFT;
    if (above(was & KEY_RIGHT, c->joyx, STICK_ON, STICK_OFF)) keys |= KEY_RIGHT;
    if (above(was & KEY_UP, -c->joyy, STICK_ON, STICK_OFF)) keys |= KEY_UP;
    if (above(was & KEY_DOWN, c->joyy, STICK_ON, STICK_OFF)) keys |= KEY_DOWN;
    /* a pad cannot press opposite directions; Pad.c prefers up and left as well */
    if (keys & KEY_UP) keys &= ~KEY_DOWN;
    if (keys & KEY_LEFT) keys &= ~KEY_RIGHT;

    /* Select replaces its three buttons until all of them are released. */
    const u16 combo = KEY_L | KEY_R | KEY_START;
    if ((keys & combo) == combo) p->selectHeld = true;
    else if ((keys & combo) == 0) p->selectHeld = false;
    if (p->selectHeld) keys = (keys & ~combo) | ((keys & combo) == combo ? KEY_SELECT : 0);

    p->keys = keys;
    p->x = without_dead_zone(c->joyx);
    p->y = without_dead_zone(c->joyy);
}

u16 input_ds_keys(int player)
{
    if (player < 0 || player >= PLAYERS || sHold) return 0;
    return sPad[player].keys & ~sBlocked[player];
}

u16 input_pressed_by(int player) { return sPressed[player]; }
u16 input_pressed(void) { return sPressed[0] | sPressed[1]; }

void input_hold(bool on)
{
    if (on) VIB_StopPulse();
    sHold = on;
    for (int i = 0; i < PLAYERS; i++) sBlocked[i] = sPad[i].keys;
}

bool input_reset_requested(void)
{
    bool r = sResetWanted;
    sResetWanted = false;
    return r;
}

/* Stick position -127..127; the D-pad counts as full deflection. */
void input_analog(int player, int *x, int *y)
{
    *x = *y = 0;
    if (player < 0 || player >= PLAYERS || sHold) return;
    const PadState *p = &sPad[player];
    *x = p->x != 0 ? p->x : p->keys & KEY_LEFT ? -127 : p->keys & KEY_RIGHT ? 127 : 0;
    *y = p->y != 0 ? p->y : p->keys & KEY_UP ? -127 : p->keys & KEY_DOWN ? 127 : 0;
}

/* The registers that Pad.c and the movie player read: a pressed button is a 0 bit. */
static void write_registers(u16 keys)
{
    *(vu16 *)DSREG(0x04000130) = ~keys & 0x3ff;
    *(vu16 *)DSSHARED(0x02ffffa8) = (~keys & 0xc00) | 0x2000; /* debug button up, lid open */
}

static void rumble_update(void);

/* KallistiOS keeps a pulled controller with its last buttons for about two seconds, because a busy
 * memory card can silence a port for a moment. After three missed calls (0.2 s) the buttons are let go. */
static bool answers(const maple_device_t *dev) { return dev->valid + 3 > MAPLE_DEV_VALID_TIMEOUT; }

static u32 sSkipFrames;

void dc_skip_intro(void) { sSkipFrames = 40 * 60; }

/* After a restart logos and movie are skipped with the button that skips them anyway. */
static u16 skip_key(void)
{
    if (sSkipFrames == 0 || sHold) return 0;
    sSkipFrames = notice_at_title() ? 0 : sSkipFrames - 1;
    return sSkipFrames & 4 ? KEY_A : 0;
}

void input_init(void)
{
    assign_ports();
    write_registers(0);
}

void input_poll(void)
{
    const u32 all = CONT_A | CONT_B | CONT_X | CONT_Y | CONT_START;
    bool chord = false;
    assign_ports();
    for (int i = 0; i < PLAYERS; i++) {
        maple_device_t *dev = input_pad(i);
        const cont_state_t *c = dev != NULL && answers(dev) ? maple_dev_status(dev) : NULL;
        u16 was = sPad[i].keys;
        if (c != NULL) {
            read_pad(&sPad[i], c);
            chord = chord || (c->buttons & all) == all;
        } else {
            sPad[i] = (PadState){ 0 };
        }
        sPressed[i] = sPad[i].keys & ~was;
        sBlocked[i] &= sPad[i].keys;
    }
    if (chord && !sResetChord) sResetWanted = true;
    sResetChord = chord;
    write_registers(input_ds_keys(0) | skip_key());
    rumble_update();
}

/* --- vibration ----------------------------------------------------------------------------------------
 * The original pack switches a motor on and off: pulse_num pulses, a rest, and that repeat_num times
 * (times in 1/1000 s and shorter than a frame). The Jump Pack gets one vibration of the same total
 * length, renewed or stopped once per frame. */

int LocalPlayer_Current(void) __attribute__((weak)); /* local_session.c: whose code runs */
int LocalPlayer_InRacer(void) __attribute__((weak));

typedef struct {
    u32 pulseCount;
    u32 rest;
    u32 on[6], off[6];
    u32 repeat;
} VIBPulseState;

static struct {
    u64 end;                                    /* ms */
    purupuru_effect_t effect;
    bool active, send;
} sRumble[PLAYERS];

static maple_device_t *jump_pack(int player)
{
    maple_device_t *pad = input_pad(player);
    if (pad == NULL) return NULL;
    for (int unit = 1; unit < MAPLE_UNIT_COUNT; unit++) {
        maple_device_t *dev = maple_enum_dev(pad->port, unit);
        if (dev != NULL && (dev->info.functions & MAPLE_FUNC_PURUPURU)) return dev;
    }
    return NULL;
}

BOOL VIB_Init(void) { return TRUE; }

BOOL VIB_IsExistPulse(void)
{
    for (int i = 0; i < PLAYERS; i++) {
        if (jump_pack(i) != NULL) return TRUE;
    }
    return FALSE;
}

void VIB_StartPulse(const VIBPulseState *s)
{
    int player = LocalPlayer_Current != NULL ? LocalPlayer_Current() : 0;
    u32 on = 0, off = 0;
    if (player < 0 || player >= PLAYERS) return;
    for (u32 i = 0; i < s->pulseCount && i < 6; i++) {
        on += s->on[i];
        off += s->off[i];
    }
    if (on == 0) return;
    /* Longer pulses and more of them per second feel stronger. */
    u32 cycle = on + off + s->rest;
    u32 strength = 2 + on * 12 / cycle + (s->on[0] >= 12);
    sRumble[player].effect = (purupuru_effect_t){
        .cont = true, .motor = 1, .fpow = strength > 7 ? 7 : strength, .freq = 26, .inc = 0,
    };
    sRumble[player].end = timer_ms_gettime64() + cycle * (s->repeat != 0 ? s->repeat : 1);
    sRumble[player].active = sRumble[player].send = true;
}

void VIB_StopPulse(void)
{
    /* A racer stops only the pad of its own player, everything else stops both. */
    int only = LocalPlayer_InRacer != NULL && LocalPlayer_InRacer() ? LocalPlayer_Current() : -1;
    for (int i = 0; i < PLAYERS; i++) {
        if (sRumble[i].active && (only < 0 || only == i)) sRumble[i].end = 0;
    }
}

static void rumble_update(void)
{
    u64 now = 0;
    for (int i = 0; i < PLAYERS; i++) {
        if (!sRumble[i].active) continue;
        if (now == 0) now = timer_ms_gettime64();
        if (now >= sRumble[i].end && sRumble[i].effect.fpow != 0) {
            sRumble[i].effect = (purupuru_effect_t){ .motor = 1 };
            sRumble[i].send = true;
        }
        if (!sRumble[i].send) continue;
        maple_device_t *dev = jump_pack(i);
        if (dev != NULL && purupuru_rumble(dev, &sRumble[i].effect) == MAPLE_EAGAIN) continue;
        sRumble[i].send = false;
        if (sRumble[i].effect.fpow == 0) sRumble[i].active = false;
    }
}
