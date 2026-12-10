// Recovered from em42.cpp: em42_die at 0x38d960, 912 bytes.
// em42_die

#ifndef RECOVERED_EM42_DIE_CPP
#define RECOVERED_EM42_DIE_CPP

#include "include/vu0.h"

class classEFFECT;
class classSCREEN_EFFECT;
class classENEMY_MAN;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_set(int frame, int blend);
};

struct EM42_SHARE {
    unsigned char _pad_0[0x27];
    unsigned char m27;
    unsigned char m28;
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;
    unsigned char mId;
    unsigned char _pad_3[0x16 - 3];
    unsigned char mRno2;
    unsigned char _pad_17[0x30 - 0x17];
    unsigned long mCondition2;
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];
    unsigned char _pad_a0[0xe0 - 0xa0];
    unsigned char *me0;
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE *mpMotion_spline;
    unsigned char _pad_220[0x4cd - 0x220];
    signed char m4cd;
};

extern EM42_SHARE * DAT_004b1f0c __attribute__((section(".sdata")));
extern classSCREEN_EFFECT DAT_004e6980;
extern classENEMY_MAN DAT_004e7ce0;

extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void se_call_setid_com(unsigned int, classEMNPC_EX *, unsigned char, unsigned char, unsigned char *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" classEFFECT * Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
extern "C" void quake_on(classSCREEN_EFFECT *, unsigned char, unsigned short, unsigned short, unsigned short);
extern "C" void kill_set(classENEMY_MAN *, classEMNPC_EX *);

void em42_die(classEMNPC_EX * pEm)
{
    sceVu0FVECTOR pos;

    pEm->mCondition2 |= 4ULL << 32;
    switch (pEm->mRno2) {
    case 0:
        pEm->mRno2++;
        pEm->m4cd = -1;
        com_wep_ex_motion_set(pEm, 0, 0);
        se_call_setid_com(0x0942090c, pEm, pEm->mGroup, pEm->mId, pEm->me0 + 0x530, 0, 0, 0);
        switch (DAT_004b1f0c->m27) {
        case 0:
            DAT_004b1f0c->m28 = 0;
            pEm->mpMotion_spline->frame_set(2630, 64);
            break;
        case 3:
            DAT_004b1f0c->m28 = 0;
            pEm->mpMotion_spline->frame_set(2630, 64);
            break;
        case 4:
            DAT_004b1f0c->m28 = 1;
            pEm->mpMotion_spline->frame_set(2631, 64);
            break;
        case 1:
            DAT_004b1f0c->m28 = 0;
            pEm->mpMotion_spline->frame_set(2628, 64);
            break;
        case 2:
            DAT_004b1f0c->m28 = 1;
            pEm->mpMotion_spline->frame_set(2629, 64);
            break;
        default:
            DAT_004b1f0c->m28 = 0;
            pEm->mpMotion_spline->frame_set(2628, 64);
            break;
        }
        frame_add_set(pEm->mpMotion_spline, 192, 0);
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion_spline, 0) == 27) {
            sceVu0CopyVector(pos, (float *)(pEm->me0 + 0x230));
            pos[1] = pEm->mPos[1];
            Set_tbl_efc_pos(51, 1, 0x8000, pEm->mPos);
            quake_on(&DAT_004e6980, 0, 0, 1280, 60);
        }
        if (pEm->mpMotion_spline->v1(0)) {
            pEm->mRno2++;
            com_wep_ex_motion_set(pEm, 0, 0);
            if (DAT_004b1f0c->m28) {
                pEm->mpMotion_spline->frame_set(2634, 0x40040);
            } else {
                pEm->mpMotion_spline->frame_set(2635, 0x40040);
            }
        }
        break;
    case 2:
        if (frame_no_get(pEm->mpMotion_spline, 0) == 265) {
            sceVu0CopyVector(pos, (float *)(pEm->me0 + 0x230));
            pos[1] = pEm->mPos[1];
            Set_tbl_efc_pos(51, 1, 0x8000, pos);
            quake_on(&DAT_004e6980, 0, 0, 1280, 60);
        }
        if (pEm->mpMotion_spline->v1(0)) {
            pEm->mRno2++;
            kill_set(&DAT_004e7ce0, pEm);
        }
        break;
    case 3:
        break;
    }
}

#endif
