#include <nitro/types.h>

typedef struct {
    s16 value;
    u8 index;
    u8 pad;
} UnkAdpcm_020c8c50;

typedef struct UnkStrm_020c8c50 UnkStrm_020c8c50;

struct UnkStrm_020c8c50 {
    u8 pad0[0xc8];
    u8 format;
    u8 loop;
    u8 channels;
    u8 padcb;
    u16 rate;
    u16 padce;
    u32 loopStart;
    u32 loopEnd;
    u32 dataOffset;
    u32 blockCount;
    u32 blockSize;
    u32 blockSamples;
    u32 lastBlockSize;
    u32 lastBlockSamples;
    u8 padf0[0x10];
    UnkAdpcm_020c8c50 adpcm[6];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 seek : 1;
    s32 finished : 1;
    s32 mute : 1;
    s32 finishCount;
    s32 stopped;
    u8 pad124[0x18];
    void (*callback)(s32 type, s32 num, void **items, u32 len, s32 fmt, void *arg);
    void *callbackArg;
    void *reqFunc;
    u8 pad148[0x20];
    u32 cur;
    void *setup;
    void *stop;
    s32 (*read)(UnkStrm_020c8c50 *s, void *buf, s32 size, u32 offset);
};

typedef struct {
    u8 pad0[8];
    UnkStrm_020c8c50 *owner;
    s32 type;
    s32 num;
    void *items[6];
    u32 len;
} UnkNode_020c8c50;

typedef struct {
    s32 initialized;
    u8 *heap;
    u8 *buffer;
} UnkStrmMgr_020c8c50;

extern UnkStrmMgr_020c8c50 sState_sndarc_stream;
extern u8 sDecodeBufferMutex[];
extern const s16 kAdpcmStepTable[];
extern const s8 kAdpcmIndexTable[];

void OS_LockMutex(void *mutex);
void OS_UnlockMutex(void *mutex);
void MI_CpuFill8(void *dst, u8 v, u32 size);
void MI_CpuCopy8(const void *src, void *dst, u32 size);
void DC_FlushRange(void *addr, u32 size);
void ArcStrm_ChangeStrm(UnkStrm_020c8c50 *s);

#pragma thumb on
#pragma always_inline on

static inline s16 DecodeNibble(s32 code, UnkAdpcm_020c8c50 *st)
{
    s32 step;
    s32 value;
    s32 index;
    s32 diff;

    value = st->value;
    index = st->index;
    step = kAdpcmStepTable[index];
    diff = step >> 3;

    if (code & 4) {
        diff += step;
    }
    if (code & 2) {
        diff += step >> 1;
    }
    if (code & 1) {
        diff += step >> 2;
    }
    if (code & 8) {
        value -= diff;
        if (value < -0x8000) {
            value = -0x8000;
        }
    } else {
        value += diff;
        if (value > 0x7fff) {
            value = 0x7fff;
        }
    }
    index += kAdpcmIndexTable[code];
    if (index < 0) {
        index = 0;
    } else if (index > 0x58) {
        index = 0x58;
    }
    st->value = value;
    st->index = index;
    return value;
}

static inline void DecodeAdpcm(s16 *dst, const u8 *src, UnkAdpcm_020c8c50 *st, u32 offset, u32 samples)
{
    u32 i;
    u32 end = offset + samples;

    if (offset == 0) {
        const u16 *hdr = (const u16 *)src;
        src += 4;
        st->value = hdr[0];
        *(u16 *)&st->index = hdr[1];
    }
    i = offset;
    if (i & 1) {
        *dst = DecodeNibble((*src >> 4) & 0xf, st);
        dst++;
        i++;
        src++;
    }
    while (i < (end & ~1)) {
        *dst++ = DecodeNibble(*src & 0xf, st);
        *dst++ = DecodeNibble((*src >> 4) & 0xf, st);
        i += 2;
        src++;
    }
    if (i < end) {
        *dst = DecodeNibble(*src & 0xf, st);
    }
}

static inline s32 GetFormat(s32 f)
{
    switch (f) {
    case 0:
        return 0;
    default:
        return 1;
    }
}

void ArcStrm_FillBuffers(UnkNode_020c8c50 *node)
{
    UnkStrm_020c8c50 *s = node->owner;
    BOOL looped;
    u32 destOffset;
    u32 rest;
    u32 blockSize;
    u32 offset;
    u32 fileOffset;
    u32 samples;
    u32 size;
    s32 loadSize;
    s32 ch;

    if (s->finished && s->finishCount > 0) {
        s->finishCount--;
    }
    destOffset = 0;
    rest = node->len;
    while (rest != 0) {
        u32 blockSamples;
        u32 pos;
        u32 block;

        if (s->finished) {
            for (ch = 0; ch < node->num; ch++) {
                MI_CpuFill8((u8 *)node->items[ch] + destOffset, 0, rest);
            }
            break;
        }
        block = s->cur / s->blockSamples;
        if (block < s->blockCount - 1) {
            blockSize = s->blockSize;
            blockSamples = s->blockSamples;
        } else {
            blockSize = s->lastBlockSize;
            blockSamples = s->lastBlockSamples;
        }
        offset = s->cur - block * s->blockSamples;
        samples = rest;
        if (s->format != 0) {
            samples = rest >> 1;
        }
        if (s->seek) {
            if (offset == 0) {
                s->seek = FALSE;
            } else {
                samples = offset;
                offset = 0;
            }
        }
        looped = FALSE;
        if (offset + samples >= blockSamples) {
            samples = blockSamples - offset;
            if (block >= s->blockCount - 1) {
                if (s->loop) {
                    looped = TRUE;
                } else {
                    s->finished = TRUE;
                }
            }
        }
        pos = offset;
        size = samples;
        switch (s->format) {
        case 0:
            loadSize = samples;
            break;
        case 1:
            pos *= 2;
            size = samples * 2;
            loadSize = samples * 2;
            break;
        case 2:
            pos >>= 1;
            loadSize = ((offset + samples + 1) >> 1) - pos;
            if (offset == 0) {
                loadSize += 4;
            } else {
                pos += 4;
            }
            size *= 2;
            break;
        }
        fileOffset = pos + s->channels * (block * s->blockSize);
        fileOffset += s->dataOffset;
        for (ch = 0; ch < node->num; ch++) {
            void *buf;
            s32 readSize;
            u8 *dst;
            buf = (u8 *)node->items[ch] + destOffset;
            dst = buf;
            if (ch < s->channels) {
                if (s->format == 2) {
                    OS_LockMutex(sDecodeBufferMutex);
                    buf = sState_sndarc_stream.buffer;
                }
                readSize = s->read(s, buf, loadSize, fileOffset + ch * blockSize);
                if (readSize != loadSize) {
                    size = 0;
                    samples = 0;
                    looped = FALSE;
                    s->finished = TRUE;
                    if (s->format == 2) {
                        OS_UnlockMutex(sDecodeBufferMutex);
                    }
                    break;
                }
                if (s->format == 2) {
                    UnkAdpcm_020c8c50 *st = &s->adpcm[ch];
                    DecodeAdpcm((s16 *)dst, sState_sndarc_stream.buffer, st, offset, samples);
                    OS_UnlockMutex(sDecodeBufferMutex);
                }
            } else if (s->mute) {
                MI_CpuFill8(buf, 0, size);
            } else {
                MI_CpuCopy8((u8 *)node->items[0] + destOffset, buf, size);
            }
        }
        if (s->seek) {
            s->seek = FALSE;
            continue;
        }
        if (looped) {
            s->cur = s->loopStart;
        } else {
            s->cur += samples;
        }
        destOffset += size;
        rest -= size;
        if (s->finished && s->reqFunc != NULL) {
            ArcStrm_ChangeStrm(s);
        }
    }
    if (s->callback != NULL) {
        s->callback(node->type, node->num, node->items, node->len, GetFormat(s->format), s->callbackArg);
    }
    for (ch = 0; ch < node->num; ch++) {
        DC_FlushRange(node->items[ch], node->len);
    }
    if (node->type == 0) {
        s->stopped = TRUE;
    }
}

#pragma thumb reset
