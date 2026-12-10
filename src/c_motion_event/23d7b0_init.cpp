#ifndef RECOVERED_C_MOTION_EVENT_MOTION_EVENT_INIT_CPP
#define RECOVERED_C_MOTION_EVENT_MOTION_EVENT_INIT_CPP

// Recovered from c_motion_event.cpp: classMOTION_EVENT::init at 0x23d7b0,
// 136 bytes.  Unless event_no is 0xff, looks the event up through the
// gp-relative classMDR_MAN at 0x4b1bf8 and stores the result in the base's
// mpLmq (+0x38); then runs base_init(), clears the 64-word derived work
// array at +0xc0, sets the two 1.0f rate reversals (+0x1c0/+0x1c4) and
// clears mInit_need_flag (+0x1d4).
//
// The clear loop is `for (unsigned int i = 0; i < 64; i++) mWork[i] = 0;`:
// an int index makes the bound `slti`, while retail has `sltiu`.  MWCC
// unrolls the clear eight words per iteration and advances the pointer by
// 32.  The gp global must be declared in .sdata and passed both as
// --defsym DAT_004b1bf8=0x4b1bf8 and --gp 0x4b8a70.

class classMDR_MAN {
public:
    void *info_get_mot_event(unsigned char event_no);
};

extern classMDR_MAN DAT_004b1bf8 __attribute__((section(".sdata")));

class classMOTION_BASE {
public:
    char pad0[0x38];
    void *mpLmq;
    char pad1[0xc0 - 0x3c];

    void base_init();
};

class classMOTION_EVENT : public classMOTION_BASE {
public:
    unsigned int mWork[64];
    float mRot_rate_rev;
    float mPos_rate_rev;
    char pad2[0x1d4 - 0x1c8];
    unsigned char mInit_need_flag;

    void init(unsigned char event_no);
};

void classMOTION_EVENT::init(unsigned char event_no)
{
    if (event_no != 0xff)
        mpLmq = DAT_004b1bf8.info_get_mot_event(event_no);
    base_init();
    for (unsigned int i = 0; i < 64; i++)
        mWork[i] = 0;
    mRot_rate_rev = 1.0f;
    mPos_rate_rev = 1.0f;
    mInit_need_flag = 0;
}

#endif
