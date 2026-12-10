// Recovered from c_character.cpp: haziki_se_call at 0x1b3b50, 252 bytes.
// classCHARACTER::haziki_se_call

#ifndef RECOVERED_HAZIKI_SE_CALL_CPP
#define RECOVERED_HAZIKI_SE_CALL_CPP

// classCHARACTER::haziki_se_call  0x1b3b50  (252 bytes)
// Plays the weapon-repel ("haziki") sound when the material pair of the two
// hit entries is marked in the repel table.

struct HIT_WORK {
    unsigned char _pad_0[0xb0];
    unsigned long mMat0;            // +0xb0
    unsigned long mMat1;            // +0xb8
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int no);
};

extern signed char DAT_00437840[][8];

void se_call_setid_com(unsigned int id, unsigned int obj, unsigned char type, unsigned char no,
                       float *pos, unsigned int, signed char, unsigned char);

class classCHARACTER {
public:
    unsigned char _pad_0;
    unsigned char mPlayer;          // +0x1
    unsigned char _pad_2[0x90 - 2];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x638 - 0xa0];
    classHIT *mpHit;                // +0x638
    unsigned char _pad_63c;
    unsigned char mHit_no;          // +0x63d
    void haziki_se_call(unsigned char wep_id);
};

void classCHARACTER::haziki_se_call(unsigned char wep_id)
{
    HIT_WORK *pHit_wk;
    unsigned long flag0;
    unsigned long flag1;

    if (mpHit) {
        pHit_wk = mpHit->get_hit_work_adr(mHit_no);
        flag0 = (pHit_wk->mMat0 & 0x0000000700000000UL) >> 32;
        flag1 = (pHit_wk->mMat1 & 0x0000000700000000UL) >> 32;
        if (flag0 == 0 || flag1 == 0)
            return;
        if (DAT_00437840[(int)(flag1 - 1)][(int)(flag0 - 1)] & 1)
            se_call_setid_com(mPlayer == 0 ? 0x16000600UL : 0x34000600UL, (unsigned int)this, 4, wep_id,
                              mPos, 0, 0, 0);
    }
}

#endif
