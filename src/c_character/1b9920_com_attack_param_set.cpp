// Recovered from c_character.cpp: com_attack_param_set at 0x1b9920, 488 bytes.
// small clean C

#ifndef RECOVERED_COM_ATTACK_PARAM_SET_CPP
#define RECOVERED_COM_ATTACK_PARAM_SET_CPP

class classCHARACTER;

struct HIT_WORK {
    unsigned char mFlag;            // +0x0
    unsigned char _pad_1[0x5f];
    classCHARACTER *mpChar;         // +0x60
    short mAng_y;                   // +0x64
    unsigned char _pad_66[0x70 - 0x66];
    unsigned long mAttr;            // +0x70
};

class classHIT {
public:
    int mNum;                       // +0x0
    HIT_WORK *get_hit_work_adr(int no);
};

class classMOTION_SPLINE {
public:
    unsigned int seq_get(unsigned int track_no);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0xb2];
    short mAng_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x51c - 0x220];
    void *mpWep_r;                  // +0x51c
    void *mpWep_l;                  // +0x520
    unsigned char _pad_524[0x638 - 0x524];
    classHIT *mpHit;                // +0x638
    signed char mHit_type;          // +0x63c
    unsigned char mHit_no;          // +0x63d
    void com_attack_param_set(void);
};

void classCHARACTER::com_attack_param_set(void)
{
    int count0;
    int count1;

    if (!mpHit->get_hit_work_adr(mHit_no)) {
        return;
    }
    if (mHit_type <= 0) {
        for (count0 = 1; count0 < mpHit->mNum; count0++) {
            mpHit->get_hit_work_adr(count0)->mFlag = 0;
        }
        if (mpMotion_spline->seq_get(0) & 0xc0000000) {
            mpHit->get_hit_work_adr(mHit_no)->mFlag = 1;
        }
    } else {
        if (mHit_type == 1) {
            if (!mpWep_r) {
                return;
            }
        } else if (!mpWep_l) {
            return;
        }
        for (count0 = 0; count0 < mpHit->mNum; count0++) {
            mpHit->get_hit_work_adr(count0)->mFlag = 0;
        }
        if (!(mpHit->get_hit_work_adr(mHit_no)->mAttr & 0x2000000000000000)) {
            mpHit->get_hit_work_adr(mHit_no)->mFlag = 1;
            mpHit->get_hit_work_adr(mHit_no)->mpChar = this;
        } else {
            for (count1 = 0; count1 < mpHit->mNum; count1++) {
                mpHit->get_hit_work_adr(count1)->mFlag = 1;
                mpHit->get_hit_work_adr(count1)->mpChar = this;
            }
        }
    }
    mpHit->get_hit_work_adr(mHit_no)->mAng_y = mAng_y;
}

#endif
