/* Save data: the former backup chip of the game card (CARD_*) is a 64 KB image in memory, and a
 * thread of low priority keeps a compressed copy of it on a memory card (VMU).
 *
 * The game reads and writes the image and never waits for the card. The card file has two possible
 * names, used in turn: the new file is complete before the old one is deleted, so switching off
 * while saving loses at most the newest changes. If there is no room for both, the old file is
 * overwritten.
 *
 * Every save has a random number. A card with a save of another number is left alone, so a save
 * that was not loaded is never destroyed. Problems become events that notice.c shows; a damaged save
 * is only replaced after the player has agreed. */
#include <stdlib.h>
#include <string.h>
#include <dc/vmu_pkg.h>
#include <dc/vmufs.h>
#include <kos/rtc.h>
#include "dc_notice.h"

#define IMAGE_SIZE 0x10000
#define SETTLE_MS 1000                          /* wait for more changes before writing */
#define SETTLE_MAX_MS 5000
#define START_BLOCKS 17                         /* free blocks that a new save needs */
#define RETRY_MS 2000                           /* after a failed write to a card that is still there */

/* KallistiOS changes threads only every 10 ms, so the save thread computes in short pieces and the
 * game does not wake up late. */
static bool sBackground;                        /* set in the save thread */
#define PIECE 1024

static void breathe(void)
{
    if (sBackground) thd_sleep(1);
}

/* --- compression (no KOS calls in this part) --------------------------------------------------------
 * A flag byte for every 8 items, lowest bit first: 0 = one byte as it is, 1 = two bytes for a copy of
 * 3 to 18 bytes from 1 to 4096 bytes back: low 8 bits of (distance - 1), then its high 4 bits and
 * (length - 3) << 4. */
#define MIN_COPY 3
#define MAX_COPY 18
#define MAX_DISTANCE 4096
#define PACKED_MAX(n) ((n) + (n) / 8 + 16)
#define HASH_SIZE 4096
#define MAX_TRIES 24

static u32 hash3(const u8 *p) { return ((p[0] | p[1] << 8 | p[2] << 16) * 2654435761u) >> 20; }

/* work: HASH_SIZE + MAX_DISTANCE entries. n is at most 0x10000. Returns the packed size. */
static u32 pack(const u8 *src, u32 n, u8 *dst, u16 *work)
{
    u16 *head = work, *prev = work + HASH_SIZE; /* positions + 1, 0 = none; prev is a ring */
    u32 pos = 0, out = 0, flags = 0, bit = 8;
    memset(head, 0, HASH_SIZE * sizeof *head);
    u32 pause = PIECE;
    while (pos < n) {
        u32 best = 0, from = 0;
        if (pos >= pause) {
            pause = pos + PIECE;
            breathe();
        }
        if (bit == 8) {
            bit = 0;
            flags = out++;
            dst[flags] = 0;
        }
        if (pos + MIN_COPY <= n) {
            u32 limit = n - pos < MAX_COPY ? n - pos : MAX_COPY;
            u32 c = head[hash3(src + pos)];
            for (int tries = MAX_TRIES; c != 0 && pos - (c - 1) <= MAX_DISTANCE && tries != 0; tries--) {
                const u8 *a = src + c - 1, *b = src + pos;
                u32 len = 0;
                while (len < limit && a[len] == b[len]) len++;
                if (len > best) {
                    best = len;
                    from = c - 1;
                    if (len == limit) break;
                }
                u32 older = prev[(c - 1) % MAX_DISTANCE];
                if (older >= c) break;          /* its place in the ring has been used again */
                c = older;
            }
        }
        if (best >= MIN_COPY) {
            u32 d = pos - from - 1;
            dst[flags] |= 1 << bit;
            dst[out++] = (u8)d;
            dst[out++] = (u8)(d >> 8 | (best - MIN_COPY) << 4);
        } else {
            best = 1;
            dst[out++] = src[pos];
        }
        for (; best != 0; best--, pos++) {
            if (pos + MIN_COPY <= n) {
                u32 h = hash3(src + pos);
                prev[pos % MAX_DISTANCE] = head[h];
                head[h] = (u16)(pos + 1);
            }
        }
        bit++;
    }
    return out;
}

/* FALSE when the data does not decode to exactly n bytes. */
static bool unpack(const u8 *src, u32 packed, u8 *dst, u32 n)
{
    u32 in = 0, pos = 0, pause = 8 * PIECE;
    while (pos < n) {
        if (pos >= pause) {
            pause = pos + 8 * PIECE;
            breathe();
        }
        if (in >= packed) return false;
        u32 flags = src[in++];
        for (int bit = 0; bit < 8 && pos < n; bit++) {
            if (!(flags >> bit & 1)) {
                if (in >= packed) return false;
                dst[pos++] = src[in++];
                continue;
            }
            if (in + 2 > packed) return false;
            u32 d = (src[in] | (src[in + 1] & 15) << 8) + 1;
            u32 len = (src[in + 1] >> 4) + MIN_COPY;
            in += 2;
            if (d > pos || len > n - pos) return false;
            for (; len != 0; len--, pos++) dst[pos] = dst[pos - d];
        }
    }
    return in == packed;
}

static u32 crc32(const u8 *p, u32 n)
{
    u32 crc = ~0u;
    while (n-- != 0) {
        if (n % (8 * PIECE) == 0) breathe();
        crc ^= *p++;
        for (int i = 0; i < 8; i++) crc = crc >> 1 ^ (crc & 1 ? 0xedb88320u : 0);
    }
    return ~crc;
}
/* --- end of the compression ---------------------------------------------------------------------------- */

typedef struct {
    char magic[4];
    u32 id;                                     /* number of this save */
    u32 sequence;                               /* larger = newer */
    u32 imageSize, packedSize;
    u32 crc;                                    /* of the image */
} SaveHeader;

static const char kMagic[4] = { 'S', 'R', 'S', '1' };
static const char *const kFile[2] = { "RACEDATA_01", "RACEDATA_02" };

static u8 sImage[IMAGE_SIZE] __attribute__((aligned(4)));
static u8 sSnapshot[IMAGE_SIZE] __attribute__((aligned(4)));
static u32 sSaveId, sSequence;
static mutex_t sLock = MUTEX_INITIALIZER;       /* image and the times below */
static volatile bool sDirty, sFlush;
static volatile bool sBusy;                     /* sSnapshot is on its way to a card */
static u32 sChanges;                            /* counts the changes */
static u64 sFirstChange, sLastChange;
static semaphore_t sWake = SEM_INITIALIZER(0);
static volatile int sStatus;
static bool sOnCard;                            /* a card has held this save during this run */
static bool sReplaceDamaged;                    /* the player agreed */
static volatile int sEventId;                   /* NoticeId for the main thread */
static int sEventA, sEventB;
static int sNeeded, sFree;                      /* blocks, when a card is full */

static void send_event(int id)
{
    sEventA = sNeeded;
    sEventB = sFree;
    sEventId = id;
}

/* --- icon: the picture of the original in the console's menu (make_tree.py takes it from the ROM) --- */

static struct {
    u16 palette[16];                            /* ARGB4444 */
    u8 pixels[512];
} sIcon;

static void load_icon(void)
{
    DcFile f;
    if (dc_file_open(&f, "vmu_icon.bin")) dc_file_read(&f, &sIcon, sizeof sIcon);
}

/* --- card files ---------------------------------------------------------------------------------------------- */

static bool still_there(const maple_device_t *dev) { return dev->valid && maple_enum_dev(dev->port, dev->unit) == dev; }

/* Reads and checks one file. Returns 1 and the header, 0 = no such file, -1 = damaged, -2 = the card
 * itself cannot be read. */
static int read_file(maple_device_t *dev, const char *name, SaveHeader *h, u8 *image)
{
    void *file = NULL;
    int size = 0;
    vmu_pkg_t pkg;
    int r = vmufs_read(dev, name, &file, &size);
    if (r == -2) return 0;
    if (r == -1 || (r < 0 && !still_there(dev))) return -2;
    if (r < 0) return -1;
    r = -1;
    if (vmu_pkg_parse(file, size, &pkg) == 0 && pkg.data_len >= (int)sizeof *h) {
        memcpy(h, pkg.data, sizeof *h);
        if (memcmp(h->magic, kMagic, 4) == 0 && h->imageSize == IMAGE_SIZE &&
            h->packedSize <= pkg.data_len - sizeof *h &&
            unpack(pkg.data + sizeof *h, h->packedSize, image, IMAGE_SIZE) &&
            crc32(image, IMAGE_SIZE) == h->crc) {
            r = 1;
        }
    }
    free(file);
    return r;
}

typedef struct {
    int newest;                                 /* index in kFile, -1 = no valid save */
    int found;                                  /* bit per file that exists, valid or not */
    bool unreadable;
    bool unformatted;
    SaveHeader header;                          /* of the newest */
} CardState;

/* The functions of KallistiOS trust the sizes in the root block of the card: look first. */
static bool formatted(const vmu_root_t *root)
{
    for (int i = 0; i < 16; i++) {
        if (root->magic[i] != 0x55) return false;
    }
    return root->fat_size == 1 && root->fat_loc < 256 && root->dir_loc < 256 && root->dir_size >= 1 && root->dir_size <= 32
        && root->dir_size <= root->dir_loc + 1 && root->blk_cnt >= 1 && root->blk_cnt <= 241;
}

/* image receives the newest save, scratch is overwritten. */
static void examine(maple_device_t *dev, CardState *s, u8 *image, u8 *scratch)
{
    s->newest = -1;
    s->found = 0;
    vmu_root_t *root = (vmu_root_t *)scratch;
    s->unreadable = vmufs_root_read(dev, root) < 0;
    s->unformatted = !s->unreadable && !formatted(root);
    if (s->unreadable || s->unformatted) return;
    for (int i = 0; i < 2; i++) {
        SaveHeader h;
        int r = read_file(dev, kFile[i], &h, scratch);
        if (r == -2) s->unreadable = true;
        else if (r != 0) s->found |= 1 << i;
        if (r == 1 && (s->newest < 0 || (s32)(h.sequence - s->header.sequence) > 0)) {
            s->newest = i;
            s->header = h;
            if (image != NULL) memcpy(image, scratch, IMAGE_SIZE);
        }
    }
}

/* Writes the file for the image in sSnapshot; the work buffers are allocated for the call. */
static int write_card(maple_device_t *dev, const CardState *card)
{
    int target = card->newest < 0 ? 0 : card->newest ^ 1;
    int status = SAVE_ERROR;
    u8 *file = NULL;
    int size = 0;
    u8 *data = malloc(sizeof(SaveHeader) + PACKED_MAX(IMAGE_SIZE));
    u16 *work = malloc((HASH_SIZE + MAX_DISTANCE) * sizeof *work);
    if (data != NULL && work != NULL) {
        SaveHeader h = { .id = sSaveId, .sequence = sSequence + 1, .imageSize = IMAGE_SIZE };
        memcpy(h.magic, kMagic, 4);
        h.crc = crc32(sSnapshot, IMAGE_SIZE);
        h.packedSize = pack(sSnapshot, IMAGE_SIZE, data + sizeof h, work);
        memcpy(data, &h, sizeof h);
        vmu_pkg_t pkg = {
            .desc_short = "SEGA ALL-STARS", .desc_long = "Sonic & SEGA All-Stars Racing",
            .app_id = "SASASR-DC", .icon_cnt = 1, .icon_anim_speed = 0,
            .eyecatch_type = VMUPKG_EC_NONE, .data_len = sizeof h + h.packedSize,
            .icon_data = sIcon.pixels, .data = data,
        };
        memcpy(pkg.icon_pal, sIcon.palette, sizeof sIcon.palette);
        if (vmu_pkg_build(&pkg, &file, &size) < 0) file = NULL;
    }
    free(work);
    free(data);
    if (file == NULL) return SAVE_ERROR;
    int whole = (size + VMU_BLOCK_SIZE - 1) / VMU_BLOCK_SIZE * VMU_BLOCK_SIZE;
    u8 *padded = realloc(file, whole);
    if (padded == NULL) {
        free(file);
        return SAVE_ERROR;
    }
    file = padded;
    memset(file + size, 0, whole - size);
    size = whole;

    int free_blocks = vmufs_free_blocks(dev);
    int need = size / VMU_BLOCK_SIZE;
    int r = -7;
    sNeeded = need;
    sFree = free_blocks < 0 ? 0 : free_blocks;
    if (free_blocks >= need || (free_blocks >= 0 && card->found != 0)) sStatus = SAVE_WRITING;
    /* a damaged file or the older of two under the target name only wastes room */
    if (free_blocks >= 0 && (card->found >> target & 1) && vmufs_delete(dev, kFile[target]) == 0) {
        free_blocks = vmufs_free_blocks(dev);
    }
    if (free_blocks >= need) {
        r = vmufs_write(dev, kFile[target], file, size, VMUFS_OVERWRITE);
        if (r == 0 && (card->found >> (target ^ 1) & 1)) vmufs_delete(dev, kFile[target ^ 1]);
    } else if (free_blocks >= 0 && (card->found >> (target ^ 1) & 1)) {
        r = vmufs_write(dev, kFile[target ^ 1], file, size, VMUFS_OVERWRITE);
    } else if (free_blocks < 0) {
        r = -1;
    }
    free(file);
    if (r == 0) {
        sSequence++;
        status = SAVE_OK;
    } else if (r == -7) {
        status = SAVE_FULL;
    }
    return status;
}

/* Tries every card; the one with this save comes first. */
static int write_any(void)
{
    int status = SAVE_NO_CARD;
    maple_device_t *dev, *usable[8];
    CardState card, state[8];
    int count = 0;
    u8 *scratch = malloc(IMAGE_SIZE);
    if (scratch == NULL) return SAVE_ERROR;
    for (int i = 0; (dev = maple_enum_type(i, MAPLE_FUNC_MEMCARD)) != NULL; i++) {
        examine(dev, &card, NULL, scratch);
        if (card.newest >= 0 && card.header.id == sSaveId) {
            if ((s32)(card.header.sequence - sSequence) > 0) sSequence = card.header.sequence;
            free(scratch);
            return write_card(dev, &card);
        }
        if (card.unformatted) {
            if (status == SAVE_NO_CARD || status == SAVE_ERROR) status = SAVE_UNFORMATTED;
        } else if (card.unreadable) {
            if (status == SAVE_NO_CARD && still_there(dev)) status = SAVE_ERROR;
        } else if (card.newest >= 0) {
            status = SAVE_OTHER;
        } else if (card.found != 0 && !sReplaceDamaged) {
            if (status != SAVE_OTHER) status = SAVE_DAMAGED;
        } else if (count < 8) {
            usable[count] = dev;
            state[count++] = card;
        }
    }
    free(scratch);
    for (int i = 0; i < count; i++) {
        int r = write_card(usable[i], &state[i]);
        if (r == SAVE_OK) return r;
        if (r == SAVE_FULL || status == SAVE_NO_CARD || status == SAVE_UNFORMATTED) status = r;
    }
    return status;
}

/* A bit for every memory card that is plugged in. */
static u32 card_mask(void)
{
    maple_device_t *dev;
    u32 mask = 0;
    for (int i = 0; (dev = maple_enum_type(i, MAPLE_FUNC_MEMCARD)) != NULL; i++) mask |= 1u << (dev->port * 6 + dev->unit);
    return mask;
}

/* A card came while there is nothing to write. A save that nobody has loaded yet is worth a question. */
static void look_for_save(void)
{
    maple_device_t *dev;
    CardState card;
    if (sOnCard) return;
    u8 *scratch = malloc(IMAGE_SIZE);
    if (scratch == NULL) return;
    for (int i = 0; (dev = maple_enum_type(i, MAPLE_FUNC_MEMCARD)) != NULL; i++) {
        examine(dev, &card, NULL, scratch);
        if (card.newest >= 0 && card.header.id != sSaveId) {
            sStatus = SAVE_OTHER;
            send_event(NOTICE_OTHER_SAVE);
            break;
        }
    }
    free(scratch);
}

/* What the player has to know after a try. */
static void report(int before, int status, bool newChanges)
{
    static const u8 kEvent[] = {
        [SAVE_OK] = NOTICE_SAVED, [SAVE_NO_CARD] = NOTICE_REMOVED, [SAVE_FULL] = NOTICE_FULL,
        [SAVE_OTHER] = NOTICE_OTHER_SAVE, [SAVE_DAMAGED] = NOTICE_DAMAGED, [SAVE_ERROR] = NOTICE_WRITE_ERROR,
        [SAVE_UNFORMATTED] = NOTICE_UNFORMATTED,
    };
    if (status != before) {
        if (status != SAVE_OK) dbglog(DBG_WARNING, "save: %s\n", save_status_text(status));
        send_event(kEvent[status]);
    } else if (status != SAVE_OK && status != SAVE_NO_CARD && newChanges) {
        send_event(NOTICE_NOT_SAVED);
    }
}

static void *save_thread(void *unused)
{
    u64 retry = 0;
    u32 tried = 0;
    u32 cards = card_mask();
    int failure = SAVE_OK;
    (void)unused;
    sBackground = true;
    for (;;) {
        sem_wait_timed(&sWake, 500);
        u32 mask = card_mask();
        bool newCard = (mask & ~cards) != 0;
        cards = mask;
        mutex_lock(&sLock);
        u64 now = timer_ms_gettime64();
        bool newChanges = sDirty && sChanges != tried;
        bool settled = now - sLastChange >= SETTLE_MS || now - sFirstChange >= SETTLE_MAX_MS;
        bool go = sDirty && (sFlush || newCard || (newChanges && settled) || (failure == SAVE_ERROR && now >= retry));
        if (go) {
            memcpy(sSnapshot, sImage, IMAGE_SIZE);
            sDirty = false;
            sBusy = true;
            tried = sChanges;
        }
        sFlush = false;                         /* a request from here on counts for the next turn */
        mutex_unlock(&sLock);
        if (go) {
            int before = sStatus;
            if (newCard) thd_sleep(300);        /* the plug may still be moving */
            int status = write_any();
            if (status == SAVE_ERROR) {
                thd_sleep(500);                 /* until a missing card is noticed */
                cards = card_mask();
                if (cards == 0) status = SAVE_NO_CARD;
            }
            if (status == SAVE_OK) {
                sOnCard = true;
                sReplaceDamaged = false;
            } else {
                mutex_lock(&sLock);
                sDirty = true;
                mutex_unlock(&sLock);
                retry = timer_ms_gettime64() + RETRY_MS;
            }
            failure = status;
            sStatus = status;
            sBusy = false;
            report(before, status, newChanges);
        } else if (newCard) {
            thd_sleep(300);
            look_for_save();
        }
    }
    return NULL;
}

int save_status(void) { return sStatus; }

const char *save_status_text(int status)
{
    switch (status) {
    case SAVE_WRITING: return "Saving. Do not remove the VMU or switch off the power.";
    case SAVE_NO_CARD: return "No VMU found. Progress will be saved when one is inserted.";
    case SAVE_FULL: return "Not enough free blocks on the VMU. Progress has not been saved.";
    case SAVE_OTHER: return "This VMU has a different save, which was not loaded. It is left unchanged.";
    case SAVE_DAMAGED: return "The save on the VMU is damaged and could not be loaded.";
    case SAVE_UNFORMATTED: return "The VMU is not formatted.";
    case SAVE_ERROR: return "The VMU could not be written.";
    default: return "";
    }
}

/* The next message for the player, once. */
int save_event(int *a, int *b)
{
    int id = sEventId;
    *a = sEventA;
    *b = sEventB;
    sEventId = NOTICE_NONE;
    return id;
}

int save_event_waiting(void) { return sEventId; }

void save_answer(int notice, bool yes)
{
    if (!yes) return;
    if (notice == NOTICE_DAMAGED) {
        sReplaceDamaged = true;
        sFlush = true;
        sem_signal(&sWake);
    } else if (notice == NOTICE_OTHER_SAVE) {
        sDirty = false;                         /* the player gives this progress up */
        dc_soft_reset();
    }
}

/* Starts writing the last changes. TRUE while it is worth waiting. */
bool save_flush(void)
{
    static bool asked;
    if (sBusy || sFlush) return true;
    if (!sDirty || asked) return false;
    asked = true;
    sFlush = true;
    sem_signal(&sWake);
    return true;
}

/* Loads the save of the first card that has one; of several copies the newest. */
void save_load(void)
{
    maple_device_t *dev;
    CardState card;
    bool loaded = false, damaged = false, unreadable = false, unformatted = false;
    int i = 0, best = 0;
    u8 *work = malloc(2 * IMAGE_SIZE);
    if (work == NULL) arch_panic("save: no memory");
    for (; (dev = maple_enum_type(i, MAPLE_FUNC_MEMCARD)) != NULL; i++) {
        examine(dev, &card, work, work + IMAGE_SIZE);
        if (card.newest >= 0) {
            if (loaded && (card.header.id != sSaveId || (s32)(card.header.sequence - sSequence) <= 0)) continue;
            memcpy(sImage, work, IMAGE_SIZE);
            loaded = true;
            sSaveId = card.header.id;
            sSequence = card.header.sequence;
        } else if (card.unreadable) {
            unreadable = true;
        } else if (card.unformatted) {
            unformatted = true;
        } else if (card.found != 0) {
            damaged = true;
        } else {
            int n = vmufs_free_blocks(dev);
            if (n >= best) best = n + 1;        /* 0 = no usable card */
        }
    }
    free(work);
    sOnCard = loaded;
    sNeeded = START_BLOCKS;
    sFree = best > 0 ? best - 1 : 0;
    if (loaded) sStatus = SAVE_OK;
    else if (i == 0) sStatus = SAVE_NO_CARD, send_event(NOTICE_NO_VMU);
    else if (damaged) sStatus = SAVE_DAMAGED, send_event(NOTICE_DAMAGED);
    else if (best > START_BLOCKS) sStatus = SAVE_OK;
    else if (best > 0) sStatus = SAVE_FULL, send_event(NOTICE_FULL);
    else if (unformatted) sStatus = SAVE_UNFORMATTED, send_event(NOTICE_UNFORMATTED);
    else if (unreadable) sStatus = SAVE_ERROR, send_event(NOTICE_WRITE_ERROR);
}

void save_init(void)
{
    load_icon();
    memset(sImage, 0xff, IMAGE_SIZE);           /* an unused chip */
    sSaveId = (u32)rtc_unix_secs() * 2654435761u ^ (u32)timer_us_gettime64();
    save_load();
    kthread_attr_t attr = { .create_detached = true, .stack_size = 0x4000, .prio = PRIO_DEFAULT + 2, .label = "save" };
    if (thd_create_ex(&attr, save_thread, NULL) == NULL) arch_panic("save: no memory");
}

/* --- original interface ------------------------------------------------------------------------------------------ */

#define REQUEST_READ 6

void CARD_Init(void) {}
void CARD_LockBackup(u16 lock) { (void)lock; }
void CARD_UnlockBackup(u16 lock) { (void)lock; }
BOOL CARD_IdentifyBackup(u32 type) { (void)type; return TRUE; }
u32 CARD_GetResultCode(void) { return 0; }
u32 CARD_GetBackupType(void) { return 1; }

/* Reads: src = offset, dst = memory. Writes: the other way round. Finished when it returns. */
BOOL CARDi_RequestStreamCommand(u32 src, u32 dst, u32 len, void (*callback)(void *), void *arg,
                                BOOL async, u32 type, s32 retry, s32 mode)
{
    u32 offset = type == REQUEST_READ ? src : dst;
    (void)async;
    (void)retry;
    (void)mode;
    if (offset > IMAGE_SIZE) offset = IMAGE_SIZE;
    if (len > IMAGE_SIZE - offset) len = IMAGE_SIZE - offset;
    if (type == REQUEST_READ) {
        memcpy((void *)dst, sImage + offset, len);
    } else if (memcmp(sImage + offset, (const void *)src, len) != 0) {
        mutex_lock(&sLock);
        memcpy(sImage + offset, (const void *)src, len);
        sLastChange = timer_ms_gettime64();
        if (!sDirty) sFirstChange = sLastChange;
        sDirty = true;
        sChanges++;
        mutex_unlock(&sLock);
    }
    if (callback != NULL) callback(arg);
    return TRUE;
}
