// Recovered from c_md_sys.cpp: reset at 0x149f40, 1084 bytes.
// classMD_SYS::reset

#ifndef RECOVERED_RESET_CPP
#define RECOVERED_RESET_CPP

// Recovered from c_md_sys.cpp: reset at 0x149f40, 1084 bytes.
// classMD_SYS::reset: starts a new frame for the model draw system. It
// queues the texture transfers, clears the four ordering tables of the
// given buffer and enters the four tables of the buffer being drawn in the
// display list. Then it puts a pair of GS setup packets (FRAME and ZBUF) at
// the head and the tail of the semi-transparent and the shadow tables.

#ifndef RECOVERED_MD_SYS_RESET_CPP
#define RECOVERED_MD_SYS_RESET_CPP

union QWORD {
    unsigned long ul[2];
    unsigned int ui[4];
};

struct DRAW_ENV {
    unsigned char _pad_0[0x20];
    unsigned long mFrame;           // +0x20
};

class classSYSTEM {
public:
    unsigned char _pad_0[0xa];
    unsigned char mDraw_no;         // +0x0a
};

class classDISPLAY_LIST;

class classMD_SYS {
public:
    unsigned int m0;
    unsigned int m4;
    unsigned int m8;
    unsigned int _pad_c;
    QWORD mOt0[2][0x401];           // +0x0010
    QWORD mOt1[2][0x201];           // +0x8030
    QWORD mOt2[2][0x101];           // +0xc050
    QWORD mOt3[2][0x101];           // +0xe070

    void tex_trans_entry();
    void reset(unsigned int no);
};

extern classDISPLAY_LIST DAT_004ec4f0;
extern classSYSTEM DAT_004ea140;
extern DRAW_ENV *DAT_004ec27c;

extern "C" void Dma_ot_init(QWORD *, unsigned int);
extern "C" void entry(classDISPLAY_LIST *, void *, void *, unsigned int);
extern "C" QWORD *packet_malloc(classSYSTEM *, unsigned int);
extern "C" void Dma_ot_entry(QWORD *, QWORD *, QWORD *);

void classMD_SYS::reset(unsigned int no)
{
    QWORD *p;

    tex_trans_entry();
    Dma_ot_init(mOt0[no], 0x401);
    Dma_ot_init(mOt1[no], 0x201);
    Dma_ot_init(mOt2[no], 0x101);
    Dma_ot_init(mOt3[no], 0x101);
    entry(&DAT_004ec4f0, mOt0[DAT_004ea140.mDraw_no], &mOt0[DAT_004ea140.mDraw_no][0x400], 7);
    entry(&DAT_004ec4f0, mOt1[DAT_004ea140.mDraw_no], &mOt1[DAT_004ea140.mDraw_no][0x200], 8);
    entry(&DAT_004ec4f0, mOt2[DAT_004ea140.mDraw_no], &mOt2[DAT_004ea140.mDraw_no][0x100], 4);
    entry(&DAT_004ec4f0, mOt3[DAT_004ea140.mDraw_no], &mOt3[DAT_004ea140.mDraw_no][0x100], 14);

    p = packet_malloc(&DAT_004ea140, 160);
    p[0].ul[0] = 0x10000003;
    p[0].ui[2] = 0x10000000;
    p[0].ui[3] = 0x50000003;
    p[1].ul[0] = 0x8002 | ((unsigned long)0x10000000 << 32);
    p[1].ul[1] = 14;
    p[2].ul[0] = DAT_004ec27c->mFrame | ((unsigned long)0xff000000 << 32);
    p[2].ul[1] = 76;
    p[3].ul[0] = 0x310000b0 | ((unsigned long)1 << 32);
    p[3].ul[1] = 78;
    p[4].ul[0] = 0x70000000;
    p[4].ui[2] = 0;
    p[4].ui[3] = 0;
    Dma_ot_entry(&mOt2[DAT_004ea140.mDraw_no][0], p, &p[4]);
    p[5].ul[0] = 0x10000003;
    p[5].ui[2] = 0x11000000;
    p[5].ui[3] = 0x50000003;
    p[6].ul[0] = 0x8002 | ((unsigned long)0x10000000 << 32);
    p[6].ul[1] = 14;
    p[7].ul[0] = DAT_004ec27c->mFrame;
    p[7].ul[1] = 76;
    p[8].ul[0] = 0x310000b0;
    p[8].ul[1] = 78;
    p[9].ul[0] = 0x70000000;
    p[9].ui[2] = 0;
    p[9].ui[3] = 0;
    Dma_ot_entry(&mOt2[DAT_004ea140.mDraw_no][0xff], &p[5], &p[9]);

    p = packet_malloc(&DAT_004ea140, 160);
    p[0].ul[0] = 0x10000003;
    p[0].ui[2] = 0x10000000;
    p[0].ui[3] = 0x50000003;
    p[1].ul[0] = 0x8002 | ((unsigned long)0x10000000 << 32);
    p[1].ul[1] = 14;
    p[2].ul[0] = DAT_004ec27c->mFrame;
    p[2].ul[1] = 76;
    p[3].ul[0] = 0x310000b0 | ((unsigned long)1 << 32);
    p[3].ul[1] = 78;
    p[4].ul[0] = 0x70000000;
    p[4].ui[2] = 0;
    p[4].ui[3] = 0;
    Dma_ot_entry(&mOt1[DAT_004ea140.mDraw_no][0], p, &p[4]);
    p[5].ul[0] = 0x10000003;
    p[5].ui[2] = 0x11000000;
    p[5].ui[3] = 0x50000003;
    p[6].ul[0] = 0x8002 | ((unsigned long)0x10000000 << 32);
    p[6].ul[1] = 14;
    p[7].ul[0] = DAT_004ec27c->mFrame;
    p[7].ul[1] = 76;
    p[8].ul[0] = 0x310000b0;
    p[8].ul[1] = 78;
    p[9].ul[0] = 0x70000000;
    p[9].ui[2] = 0;
    p[9].ui[3] = 0;
    Dma_ot_entry(&mOt1[DAT_004ea140.mDraw_no][0x1ff], &p[5], &p[9]);
}

#endif

#endif
