// CPK partial decompression reader at 0x2a0030.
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
unsigned _CPK_fast_decompress_data(void*, void*, unsigned, unsigned);
int bzDecompress(bz_stream*);
int bzDecompressEnd(bz_stream*);

unsigned CPK_read_partial_decode(void* pSrc, void* pDst, unsigned size)
{
    if (g_cpkBytesLeft == 0) return 0;
    if (size > g_cpkBytesLeft) size = g_cpkBytesLeft;
    g_cpkBytesLeft -= size;

    switch (g_cpkDecodeState) {
    case 0: {
        unsigned result;
        if (g_cpkFastStarted == 1)
            result = _CPK_fast_decompress_data(pSrc, pDst, size, 0);
        else
            result = _CPK_fast_decompress_data(pSrc, pDst, size, 1);
        g_cpkFastStarted = 1;
        return result;
    }
    case 1:
        g_bzStream.next_in = (char*)pSrc;
        g_bzStream.next_out = (char*)pDst;
        g_bzStream.avail_in = size;
        g_bzStream.avail_out = ~0u;
        while (g_bzStream.avail_in != 0) {
            int status = bzDecompress(&g_bzStream);
            if (status != 0 && status != 4) goto error;
        }
        return ~0u - g_bzStream.avail_out;
    error:
        bzDecompressEnd(&g_bzStream);
        return ~0u;
    }
    return 0;
}
