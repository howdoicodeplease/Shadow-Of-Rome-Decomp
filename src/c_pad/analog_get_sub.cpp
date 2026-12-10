#ifndef RECOVERED_C_PAD_ANALOG_GET_SUB_CPP
#define RECOVERED_C_PAD_ANALOG_GET_SUB_CPP

// Recovered from c_pad.cpp: classPAD::analog_get_sub at 0x12cd40, 360 bytes.
// Selects the left (Lx/Ly, +0x16/+0x17) or right (Rx/Ry, +0x14/+0x15)
// analog pair of the virtual pad work at +0xeec (60-byte stride), recentres
// it around 128, then scales each axis through the dead zone `free`:
//   x >  free: dankai * (x - free) / (127 - free)
//   x < -free: dankai * (x + free) / (128 - free)
//   otherwise: 0
// The asymmetric 127/128 divisor is retail's.  `free` is the dead-zone
// threshold (fukantai) and `dankai` the output step.
//
// Retail computes the sign-extended threshold in the beqz pX/pY delay slot
// and re-materialises `dankai` inside each taken arm; writing the plain
// three-way test gives that schedule.  VIRTUAL_PAD_WORK is PAD_DATA (36 B),
// PAD_CUSTOM (20 B), Original_pad_no at +0x38.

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

class PAD_CUSTOM {
public:
    unsigned int On;
    unsigned int Old;
    unsigned int Trg;
    unsigned int Rep;
    unsigned int Chg;
};

class VIRTUAL_PAD_WORK {
public:
    PAD_DATA Data;
    PAD_CUSTOM Custom;
    unsigned int Original_pad_no;
};

class PAD_WORK {
public:
    unsigned char Info[0x1c];
    unsigned char Repeat[0x1c];
    unsigned char Vib[0xc0 - 0x38];
    PAD_DATA Data;
    unsigned char Custom[0xf8 - 0xe4];
    unsigned char Custom_info[0x1fc - 0xf8];
};

class classPAD {
public:
    unsigned char mPad_dma_buff[0x500];
    PAD_WORK mPad_work[5];
    VIRTUAL_PAD_WORK mPad_work_virtual[16];

    void analog_get_sub(int virtual_pad_no, int lr_flag, short *pX,
                        short *pY, short dankai, short free);
};

void classPAD::analog_get_sub(int virtual_pad_no, int lr_flag, short *pX,
                              short *pY, short dankai, short free)
{
    VIRTUAL_PAD_WORK *p = &mPad_work_virtual[virtual_pad_no];
    int x, y;
    if (lr_flag == 0) {
        x = p->Data.Lx - 128;
        y = p->Data.Ly - 128;
    } else {
        x = p->Data.Rx - 128;
        y = p->Data.Ry - 128;
    }
    if (pX != 0) {
        if (free < x)
            *pX = dankai * (x - free) / (127 - free);
        else if (x < -free)
            *pX = dankai * (x + free) / (128 - free);
        else
            *pX = 0;
    }
    if (pY != 0) {
        if (free < y)
            *pY = dankai * (y - free) / (127 - free);
        else if (y < -free)
            *pY = dankai * (y + free) / (128 - free);
        else
            *pY = 0;
    }
}

#endif
