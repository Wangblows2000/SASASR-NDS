#include <nitro/types.h>

#pragma thumb on

typedef struct UnkStruct_020a2974 {
    u8 pad0[0x3c];
    s32 err;            /* 0x03c */
    u8 pad40[0x120 - 0x40];
    s32 done;           /* 0x120 */
    u8 pad124[0x134 - 0x124];
    s32 chunked;        /* 0x134 */
    u8 line[0xc];       /* 0x138 */
    s32 lineLen;        /* 0x144 */
    s32 remain;         /* 0x148 */
    s32 state;          /* 0x14c */
} UnkStruct_020a2974;

extern const char data_0210fe50[];
extern const char data_0210fe60[];
extern const char data_0210fe78[];
extern const char data_0210fe90[];
extern const char data_0210fea4[];

char *strchr(const char *s, s32 c);
BOOL ghiDeliverIncomingFileData(UnkStruct_020a2974 *c, const char *data, s32 len);
void ghiAppendToChunkHeaderBuffer(UnkStruct_020a2974 *c, const char *data, s32 len);
s32 ghiParseChunkSize(UnkStruct_020a2974 *c);
void gsDebugFormat(s32 type, s32 cat, s32 level, const char *fmt, ...);

BOOL ghiProcessIncomingFileData(UnkStruct_020a2974 *c, const char *data, s32 len) {
    char *nl;
    s32 n;

    if (c->chunked != 0) {
    while (len > 0) {
        if (c->state == 0) {
            nl = strchr(data, '\n');
            if (nl != NULL) {
                ghiAppendToChunkHeaderBuffer(c, data, nl - data);
                nl++;
                len -= nl - data;
                data = nl;
                n = c->remain = ghiParseChunkSize(c);
                if (n == -1) {
                    c->done = 1;
                    c->err = 7;
                    return FALSE;
                }
                if (n == 0) {
                    c->state = 3;
                    gsDebugFormat(8, 0, 0x20, data_0210fe50);
                } else {
                    c->state = 1;
                    gsDebugFormat(8, 0, 0x20, data_0210fe60, n);
                }
            } else {
                ghiAppendToChunkHeaderBuffer(c, data, len);
                return TRUE;
            }
        } else if (c->state == 1) {
            n = c->remain;
            if (n >= len) {
                n = len;
            }
            gsDebugFormat(8, 0, 0x20, data_0210fe78, n);
            if (!ghiDeliverIncomingFileData(c, data, n)) {
                return FALSE;
            }
            data += n;
            len -= n;
            c->remain -= n;
            if (c->remain == 0) {
                c->state = 2;
            }
        } else if (c->state == 2) {
            nl = strchr(data, '\n');
            if (nl == NULL) {
                return TRUE;
            }
            nl++;
            len -= nl - data;
            data = nl;
            c->line[0] = 0;
            c->lineLen = 0;
            c->remain = 0;
            c->state = 0;
            gsDebugFormat(8, 0, 0x20, data_0210fe90);
        } else if (c->state == 3) {
            c->done = 1;
            gsDebugFormat(8, 0, 0x20, data_0210fea4);
            return TRUE;
        } else {
            return FALSE;
        }
    }
    return TRUE;
    }
    return ghiDeliverIncomingFileData(c, data, len);
}

#pragma thumb reset
