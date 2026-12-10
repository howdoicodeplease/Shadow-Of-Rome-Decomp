// CPK_close_partial_decode  0x2a0130  (64 bytes)  from bzip2.cpp
// Switch on the gp-relative partial-decode state: case 1 shuts the bz_stream
// decoder down, case 0 does nothing; returns 0 either way.
//
// The two-case compare tree (beq 1; beqz 0; b end) requires a switch rather
// than an if, and case 0 must be written before case 1 to get retail's order.
// bzDecompressEnd's stream lives at 0x53e050 (lui 0x54 / addiu -8112).

class bz_stream {
public:
    char pad0[0x18];
    void *state;
    void *bzalloc;
    void (*bzfree)(void *, void *);
    void *opaque;
};

extern bz_stream g_bzStream;
extern int g_cpkDecodeState __attribute__((section(".sdata")));

extern "C" int bzDecompressEnd__FP9bz_stream(bz_stream *strm);

unsigned int CPK_close_partial_decode()
{
    switch (g_cpkDecodeState) {
    case 0:
        break;
    case 1:
        bzDecompressEnd__FP9bz_stream(&g_bzStream);
        break;
    }
    return 0;
}
