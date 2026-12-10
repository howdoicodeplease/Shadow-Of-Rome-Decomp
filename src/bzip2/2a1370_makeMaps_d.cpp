// makeMaps_d  0x2a1370  (80 bytes)  from decompress.c (bzip2)
// bzip2's makeMaps_d: reset nInUse and collect every set inUse[] index into
// seqToUnseq, incrementing nInUse as it goes.
//
// This unit is compiled with the older 3.0-011126 toolchain: the retail 3.0b38
// build strength-reduces the inUse[] base into the loop register instead of the
// explicit `addu s,index` and differs by ten words.

struct DState {
    char pad0[0xc64];
    int nInUse;
    int inUse[256];
    char pad1[0x10a8 - 0x1068];
    unsigned char seqToUnseq[256];
};

void makeMaps_d(DState *s)
{
    int i;
    s->nInUse = 0;
    for (i = 0; i < 256; i++) {
        if (s->inUse[i]) {
            s->seqToUnseq[s->nInUse] = i;
            s->nInUse++;
        }
    }
}
