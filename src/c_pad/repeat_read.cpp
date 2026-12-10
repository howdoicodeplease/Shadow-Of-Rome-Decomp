#ifndef RECOVERED_C_PAD_REPEAT_READ_CPP
#define RECOVERED_C_PAD_REPEAT_READ_CPP

// Recovered from c_pad.cpp: classPAD::repeat_read at 0x12d320, 152 bytes.
// Scans bits 0..23 of PAD_DATA::On/Trg and updates PAD_REPEAT::Timer[i].
//   - On clear: Timer[i] = Start.
//   - On set, Trg set: rep |= mask.
//   - On set, Trg clear: Timer[i]--; when it reaches 0, Timer[i] = Next and
//     rep |= mask.
// The final rep is written to PAD_DATA::Rep.
//
// Writing the positive form `if (on & mask) { ... } else { Timer=Start; }`
// is what puts the Start path out of line (retail's `beqz` to 0x12d390) and
// keeps the loop counter in a3; the inverted `(on & mask) == 0` form rotates
// the branches and costs 21 words.  The Timer decrement must be written as a
// reload: `Timer[i]--; if (Timer[i] == 0)`, so MWCC emits the second lbu.

class PAD_REPEAT {
public:
    unsigned char Start;
    unsigned char Next;
    unsigned char Start_old;
    unsigned char Next_old;
    unsigned char Timer[24];
};

class PAD_DATA {
public:
    unsigned int On;
    unsigned int Old;
    unsigned int Trg;
    unsigned int Chg;
    unsigned int Rep;
    unsigned char Rx, Ry, Lx, Ly, Lr, Ll, Lu, Ld;
    unsigned char Ru, Rr, Rd, Rl, L1, R1, L2, R2;
};

class PAD_WORK {
public:
    unsigned char Info[0x1c];
    PAD_REPEAT Repeat;
    unsigned char Vib[0xc0 - 0x38];
    PAD_DATA Data;
    unsigned char Custom[0xf8 - 0xe4];
    unsigned char Custom_info[0x1fc - 0xf8];
};

class classPAD {
public:
    void repeat_read(PAD_WORK *pPad_work);
};

void classPAD::repeat_read(PAD_WORK *pPad_work)
{
    PAD_DATA *pData = &pPad_work->Data;
    PAD_REPEAT *pRepeat = &pPad_work->Repeat;
    unsigned int on = pData->On;
    unsigned int trg = pData->Trg;
    unsigned int rep = 0;
    unsigned int mask;
    unsigned int i;
    for (i = 0; i < 24; i++) {
        mask = 1 << i;
        if (on & mask) {
            if (trg & mask) {
                rep |= mask;
            } else {
                pRepeat->Timer[i]--;
                if (pRepeat->Timer[i] == 0) {
                    pRepeat->Timer[i] = pRepeat->Next;
                    rep |= mask;
                }
            }
        } else {
            pRepeat->Timer[i] = pRepeat->Start;
        }
    }
    pData->Rep = rep;
}

#endif
