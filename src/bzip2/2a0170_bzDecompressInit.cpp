// bzip2 stream initialization at 0x2a0170.
class bz_stream;
struct DState {
    bz_stream* strm;
    int state;
    char beforeBits[0x18 - 8];
    unsigned bsBuff;
    int bsLive;
    int blockSize100k;
    int smallDecompress;
    int currBlockNo;
    int verbosity;
    char beforeBuffers[0xc48 - 0x30];
    void* tt;
    void* ll16;
    void* ll4;
    char beforeCrc[0xc60 - 0xc54];
    unsigned calculatedCombinedCRC;
    char rest[0xfda0 - 0xc64];
};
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
void* CPK_malloc(void*, int, int);
void CPK_free(void*, void*);
int bzDecompressInit(bz_stream* strm, int verbosity, int small)
{
    if (strm == 0) return -2;
    if (small != 0 && small != 1) return -2;
    if (verbosity < 0 || verbosity > 4) return -2;
    if (strm->bzalloc == 0) strm->bzalloc = CPK_malloc;
    if (strm->bzfree == 0) strm->bzfree = CPK_free;

    DState* s = (DState*)strm->bzalloc(strm->opaque, sizeof(DState), 1);
    if (s == 0) return -3;
    s->strm = strm;
    strm->state = s;
    s->state = 10;
    s->bsLive = 0;
    s->bsBuff = 0;
    s->calculatedCombinedCRC = 0;
    strm->total_in_lo32 = 0;
    strm->total_out_lo32 = 0;
    s->smallDecompress = small;
    s->ll4 = 0;
    s->ll16 = 0;
    s->tt = 0;
    s->currBlockNo = 0;
    s->verbosity = verbosity;
    return 0;
}
