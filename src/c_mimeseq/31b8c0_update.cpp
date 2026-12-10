#ifndef RECOVERED_C_MIMESEQ_UPDATE_CPP
#define RECOVERED_C_MIMESEQ_UPDATE_CPP

// Recovered from c_mimeseq.cpp: classMIMESEQ::update at 0x31b8c0, 124
// bytes.  Returns while m7c (+0x7c) is clear or the global at 0x4ea198 has
// bit 0x20; if m1d (+0x1d) is set it flags m74 (+0x74); otherwise it
// locates the entry at `mpData + *(mpData + 8) + m1c * 12` and calls
// mpModel->shape_move_parts(entry[1]).
//
// The final pointer needs its own local (`unsigned char *p = pPointer +
// m1c * 12; p[1]`): indexing pPointer in place encodes the last addu as
// `v0,v0,a2`, while the separate pointer gives retail's `addu v0,a2,v0`.

class classMODEL_BASE {
public:
    void shape_move_parts(unsigned int parts_no);
};

extern unsigned int DAT_004ea198;

class classMIMESEQ {
public:
    char pad0[0x10];
    classMODEL_BASE *mpModel;
    unsigned char *mpData;
    char pad1[0x1c - 0x18];
    unsigned char m1c;
    unsigned char m1d;
    char pad2[0x74 - 0x1e];
    unsigned int m74;
    char pad3[0x7c - 0x78];
    unsigned char m7c;

    void update();
};

void classMIMESEQ::update()
{
    if (m7c == 0)
        return;
    if (DAT_004ea198 & 0x20)
        return;
    if (m1d != 0) {
        m74 |= 1;
        return;
    }
    unsigned char *pPointer = mpData;
    pPointer += *(unsigned int *)(pPointer + 8);
    unsigned char *p = pPointer + m1c * 12;
    mpModel->shape_move_parts(p[1]);
}

#endif
