// Recovered from c_character.cpp: aux_control_end at 0x1ba1e0, 372 bytes.
// c_character; mAux_frame declared unsigned int (the implicit int conversion at frame_add_set makes the a1 load come first, so this stays coalesced in a0)

#ifndef RECOVERED_AUX_CONTROL_END_CPP
#define RECOVERED_AUX_CONTROL_END_CPP

// classCHARACTER::aux_control_end  0x1ba1e0  (372 bytes)
// Ends an auxiliary control: clears the aux callback; for a nested aux
// control restores the saved state (routine numbers, condition, status,
// motion speeds and frame), otherwise moves to the wait (0), recovery (1)
// or follow-up (2) routine.

class classMOTION_SPLINE {
public:
    void frame_add_set(int frame, unsigned int attr);
};

class classPLAYER;
void Pl_wait_param_set(classPLAYER *pPl, int);

extern unsigned int DAT_004376f0[];

class classCHARACTER {
public:
    unsigned char _pad_0;
    unsigned char mChr_type;        // +0x1
    unsigned char _pad_2[0x14 - 2];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned long mStatus;          // +0x28
    unsigned long mStatus2;         // +0x30
    unsigned char _pad_38[0x21c - 0x38];
    classMOTION_SPLINE *mpMot;      // +0x21c
    unsigned char _pad_220[0x244 - 0x220];
    float mMot_spd;                 // +0x244
    float mMot_spd2;                // +0x248
    unsigned char _pad_24c[0x48c - 0x24c];
    unsigned char m48c;             // +0x48c
    unsigned char _pad_48d;
    signed char m48e;               // +0x48e
    unsigned char _pad_48f[0x4c8 - 0x48f];
    unsigned char m4c8;             // +0x4c8
    unsigned char _pad_4c9[0x4cd - 0x4c9];
    unsigned char m4cd;             // +0x4cd
    unsigned char _pad_4ce[0x55c - 0x4ce];
    signed char mAux_nest;          // +0x55c
    unsigned char mAux_rno1;        // +0x55d
    unsigned char mAux_rno2;        // +0x55e
    unsigned char mAux_rno3;        // +0x55f
    unsigned int mAux_frame;        // +0x560
    unsigned char _pad_564[4];
    unsigned long mAux_condition;   // +0x568
    unsigned long mAux_status;      // +0x570
    float mAux_mot_spd;             // +0x578
    float mAux_mot_spd2;            // +0x57c
    void *mpAux_func;               // +0x580
    void *mpAux_obj;                // +0x584
    unsigned char _pad_588[0x664 - 0x588];
    signed char m664;               // +0x664
    unsigned char _pad_665[3];
    unsigned char m668;             // +0x668
    unsigned char _pad_669[0x678 - 0x669];
    unsigned int m678;              // +0x678
    void aux_control_end(int mode);
};

void classCHARACTER::aux_control_end(int mode)
{
    mpAux_func = 0;
    mpAux_obj = 0;
    if (mCondition & 0x0020000000000000UL) {
        if (mAux_nest <= 0) {
            switch (mode) {
            case 0:
                if (mChr_type == 0)
                    Pl_wait_param_set((classPLAYER *)this, -1);
                break;
            case 1:
                if (m48e) {
                    m48c = 0;
                    m48e = 0;
                    m4cd = 0;
                    m4c8 = 0;
                }
                m664 = 2;
                m668 = 4;
                m678 = DAT_004376f0[m664];
                if (mChr_type == 0)
                    *(unsigned int *)&mRno0 = mRno0 + 0x13600;
                break;
            case 2:
                *(unsigned int *)&mRno0 = mRno0 + 0x900;
                break;
            }
        } else {
            if (!(mStatus2 & 0x4fe)) {
                *(unsigned int *)&mRno0 = mRno0 + ((mAux_rno1 << 8) + ((mAux_rno3 << 24) + (mAux_rno2 << 16)));
                mCondition = mAux_condition;
                mStatus = mAux_status;
                mMot_spd = mAux_mot_spd;
                mMot_spd2 = mAux_mot_spd2;
                mpMot->frame_add_set(mAux_frame, 0);
            }
        }
    }
}

#endif
