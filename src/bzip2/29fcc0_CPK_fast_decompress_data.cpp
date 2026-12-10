// CPK sliding-window decoder at 0x29fcc0. The local byte-stream helpers
// are emitted before the decoder so it can use their register clobber sets.
/* bzip2.cpp: byte-stream wrapper around a caller-supplied buffer. */

extern unsigned char *g_pBuffer_base __attribute__((section(".sdata")));
extern unsigned char *g_pBuffer __attribute__((section(".sdata")));

static int BS_open(unsigned char *p)
{
    g_pBuffer_base = p;
    g_pBuffer = p;
    return 0;
}

/* bzip2.cpp: read one byte and advance the buffer cursor. */

extern unsigned char *g_pBuffer __attribute__((section(".sdata")));

static unsigned char BS_get_byte(void)
{
    return *g_pBuffer++;
}

/* bzip2.cpp: number of bytes consumed since BS_open. */

extern unsigned char *g_pBuffer_base __attribute__((section(".sdata")));
extern unsigned char *g_pBuffer __attribute__((section(".sdata")));

static int BS_close(void)
{
    return g_pBuffer - g_pBuffer_base;
}

#define SDATA __attribute__((section(".sdata")))
extern int offset SDATA;
extern int length SDATA;
extern int copied SDATA;
extern int cursor SDATA;
extern int literal SDATA;
extern unsigned flags SDATA;
extern int phase SDATA;
extern char window[4096];
static int BS_open(unsigned char*);
static unsigned char BS_get_byte();
static int BS_close();

unsigned _CPK_fast_decompress_data(void* pSrc, void* pDst, unsigned size, unsigned init)
{
    char* dest = (char*)pDst;
    BS_open((unsigned char*)pSrc);
    if (init) {
        for (offset = 0; offset < 4078; ++offset)
            window[offset] = 0;
        flags = 0;
        cursor = 4078;
        phase = 0;
    }
    while (true) {
        if (!size) break;
        switch (phase) {
        case 0:
            unsigned shifted = flags >> 1;
            flags = shifted;
            if (!(shifted & 0x100)) {
                literal = BS_get_byte();
                --size;
                flags = literal | 0xff00;
            }
            phase = 1;
            break;
        case 1:
            if (flags & 1) {
                literal = BS_get_byte();
                --size;
                *dest++ = (char)literal;
                window[cursor] = (char)literal;
                ++cursor;
                cursor &= 4095;
                phase = 0;
            } else {
                offset = BS_get_byte();
                --size;
                phase = 2;
            }
            break;
        case 2:
            length = BS_get_byte();
            --size;
            offset |= (length & 0xf0) << 4;
            length = (length & 15) + 2;
            for (copied = 0; copied <= length; ++copied) {
                literal = (unsigned char)window[(offset + copied) & 4095];
                *dest++ = (char)literal;
                window[cursor] = (char)literal;
                ++cursor;
                cursor &= 4095;
            }
            phase = 0;
            break;
        }
    }
    BS_close();
    return dest - (char*)pDst;
}
