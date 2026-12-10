// CPK partial decompression setup at 0x29ffa0.
class bz_stream {
public:
    char* next_in;
    unsigned avail_in;
    unsigned total_in_lo32;
    char* next_out;
    unsigned avail_out;
    unsigned total_out_lo32;
    void* state;
    void* (*bzalloc)(void*, int, int);
    void (*bzfree)(void*, void*);
    void* opaque;
};
extern bz_stream g_bzStream;
extern unsigned g_cpkBytesLeft __attribute__((section(".sdata")));
extern int g_cpkDecodeState __attribute__((section(".sdata")));
extern int g_cpkFastStarted __attribute__((section(".sdata")));
unsigned CPK_get_type(void*);
int bzDecompressInit(bz_stream*, int, int);

unsigned CPK_open_partial_decode(void* pSrc)
{
    const unsigned size = ((unsigned*)pSrc)[1] - 16;
    g_cpkFastStarted = 0;
    g_cpkBytesLeft = size;
    int type = CPK_get_type(pSrc);
    g_cpkDecodeState = type;
    switch (type) {
    case 0:
        goto zero;
    case 1:
        g_bzStream.bzalloc = 0;
        g_bzStream.bzfree = 0;
        g_bzStream.opaque = 0;
        return bzDecompressInit(&g_bzStream, 0, 0) != 0 ? ~0u : 0u;
    default: goto fallback;
    }
    zero: return 0;
    fallback: return 0;
}
