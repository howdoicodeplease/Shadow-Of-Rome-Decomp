#ifndef RECOVERED_C_CHARACTER_SND_SEQ_CALL_CPP
#define RECOVERED_C_CHARACTER_SND_SEQ_CALL_CPP

// Recovered from c_character.cpp: classCHARACTER::snd_seq_call at 0x1b4d10,
// 140 bytes.  Skips everything for m2 == 240, otherwise plays motion spline
// sequence 0, and when attr 0 has bit 0 set also plays sequence 1 if it
// differs from sequence 0.

class classMOTION_SPLINE {
public:
    virtual int check0(int mode);
    virtual int check1(int mode);
    unsigned int seq_get(unsigned int work_attr);
    unsigned int attr_get(unsigned int work_attr);
};

class classCHARACTER {
public:
    char pad0[2];
    unsigned char m2;
    char pad1[0x21c - 0x3];
    classMOTION_SPLINE *mpMotion;

    void snd_seq_call_main(unsigned int seq);
    void snd_seq_call();
};

void classCHARACTER::snd_seq_call()
{
    unsigned int seq0;
    unsigned int seq1;

    if (m2 == 240)
        return;
    seq0 = mpMotion->seq_get(0);
    snd_seq_call_main(seq0);
    if (mpMotion->attr_get(0) & 1) {
        seq1 = mpMotion->seq_get(1);
        if (seq0 != seq1)
            snd_seq_call_main(seq1);
    }
}

#endif
