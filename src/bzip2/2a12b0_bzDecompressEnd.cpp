// bzDecompressEnd  0x2a12b0  (188 bytes)  from decompress.c (bzip2)
// bzip2's decompress teardown: validate the stream, hand the three decode
// buffers (tt/ll16/ll4) and finally the state block back to strm->bzfree, then
// clear strm->state and return BZ_OK (0).  Any bad argument returns
// BZ_PARAM_ERROR (-2).
//
// bz_stream carries a bzalloc pointer at 0x1c between state (0x18) and bzfree
// (0x20); opaque is at 0x24.  This unit is built with the 3.0-011126 toolchain.

class bz_stream {
public:
    char pad0[0x18];
    void *state;
    void *bzalloc;
    void (*bzfree)(void *, void *);
    void *opaque;
};

class DState {
public:
    void *strm;
    char pad0[0xc48 - 4];
    void *tt;
    void *ll16;
    void *ll4;
};

int bzDecompressEnd(bz_stream *strm)
{
    DState *s;
    if (strm == 0) {
        return -2;
    }
    s = (DState *)strm->state;
    if (s == 0) {
        return -2;
    }
    if (s->strm != strm) {
        return -2;
    }
    if (s->tt != 0) {
        strm->bzfree(strm->opaque, s->tt);
    }
    if (s->ll16 != 0) {
        strm->bzfree(strm->opaque, s->ll16);
    }
    if (s->ll4 != 0) {
        strm->bzfree(strm->opaque, s->ll4);
    }
    strm->bzfree(strm->opaque, strm->state);
    strm->state = 0;
    return 0;
}
