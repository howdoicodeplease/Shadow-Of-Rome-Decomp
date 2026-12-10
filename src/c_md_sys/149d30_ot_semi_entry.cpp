// Recovered from c_md_sys.cpp: ot_semi_entry at 0x149d30, 332 bytes.
// small thread: classMD_SYS::ot_semi_entry

#ifndef RECOVERED_OT_SEMI_ENTRY_CPP
#define RECOVERED_OT_SEMI_ENTRY_CPP

// classMD_SYS::ot_semi_entry  0x149d30  (332 bytes)  from c_md_sys.cpp
// Link a semi-transparent DMA chain into OT ot_no of the current draw
// buffer, at the slot for its depth (OT 1 and 2 are clamped to their
// last slot; their slot 0 is reserved).

class QWORD {
public:
    unsigned int m[4];
};

class classMD_SYS {
public:
    unsigned char _pad_0[0x10];
    QWORD mOt0[2][1025];    // +0x10
    QWORD mOt1[2][513];     // +0x8030
    QWORD mOt2[2][257];     // +0xc050
    QWORD mOt3[2][257];     // +0xe070
    void ot_semi_entry(unsigned int *pStart, unsigned int *pEnd, unsigned int depth, unsigned int ot_no);
};

extern unsigned char DAT_004ea14a;

void Dma_ot_entry(void *pOt, void *pStart, void *pEnd);

void classMD_SYS::ot_semi_entry(unsigned int *pStart, unsigned int *pEnd, unsigned int depth, unsigned int ot_no)
{
    unsigned int z;

    switch (ot_no) {
    case 0:
        Dma_ot_entry(&mOt0[DAT_004ea14a][depth >> 14], pStart, pEnd);
        break;
    case 1:
        z = (depth >> 15) + 1;
        if (z >= 512)
            z = 511;
        Dma_ot_entry(&mOt1[DAT_004ea14a][z], pStart, pEnd);
        break;
    case 2:
        z = (depth >> 16) + 1;
        if (z >= 256)
            z = 255;
        Dma_ot_entry(&mOt2[DAT_004ea14a][z], pStart, pEnd);
        break;
    case 3:
        Dma_ot_entry(&mOt3[DAT_004ea14a][depth >> 16], pStart, pEnd);
        break;
    }
}

#endif
