// Recovered from em22.cpp: em22_avoid at 0x35da00, 364 bytes.
// em22 avoid step; m21 > rand+1 reads m21 first

// em22_avoid at 0x35da00, 364 bytes.

#ifndef RECOVERED_EM22_AVOID_CPP
#define RECOVERED_EM22_AVOID_CPP

class classEMNPC_CORE;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int motion_end_check(int no);
    virtual void motion_set(int no, int blend);
};

struct EM22_FREE {
    unsigned char _pad_0[0x19];
    unsigned char m19;         // +0x19
    unsigned char _pad_1a[0x20 - 0x1a];
    unsigned char m20;         // +0x20
    unsigned char m21;         // +0x21
    unsigned char _pad_22;
    unsigned char m23;         // +0x23
    unsigned short m24;        // +0x24
    unsigned char _pad_26[0x36 - 0x26];
    unsigned char m36;         // +0x36
    unsigned char m37;         // +0x37
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[23];
    unsigned char mRno3;       // +0x17
    unsigned char _pad_18[8];
    unsigned long mCondition;  // +0x20
    unsigned char _pad_28[0x21c - 0x28];
    classMOTION_SPLINE * mpMotion_spline; // +0x21c
    unsigned char _pad_220[0x4cd - 0x220];
    unsigned char m4cd;        // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classOBJ_MODEL * mpTarget; // +0x514
    unsigned char _pad_518[0x9a0 - 0x518];
    EM22_FREE mFree;           // +0x9a0
};

extern unsigned int DAT_004ec270;
#define RAND_STEP() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void em_com_attack_horming(classEMNPC_CORE *, classOBJ_MODEL *, int);
extern "C" void em22_set_guard_type(classEMNPC_EX *);

unsigned char em22_avoid(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree;

    pFree = &pEm->mFree;
    switch (pEm->mRno3) {
    case 0:
        pFree->m23 = 0;
        pFree->m37 = 0;
        pFree->m19 = 0;
        pEm->mCondition |= 2;
        pEm->mpMotion_spline->motion_set(2567, 64);
        frame_add_set(pEm->mpMotion_spline, 320, 0);
        pFree->m36 = 0;
        if (pFree->m24) {
            if (pFree->m21 > (RAND_STEP() & 1) + 1) {
                pFree->m36 = 1;
                pFree->m20 = 50;
            } else {
                pFree->m20 = 2;
            }
        } else {
            pFree->m20 = 1;
        }
        pEm->mRno3++;
        break;
    case 1:
        if (pEm->mpMotion_spline->motion_end_check(0)) {
            pEm->m4cd = 1;
            return 1;
        }
        break;
    }
    em_com_attack_horming((classEMNPC_CORE *)pEm, pEm->mpTarget, 96);
    em22_set_guard_type(pEm);
    pEm->mCondition |= 0x20000000;
    return 0;
}

#endif
