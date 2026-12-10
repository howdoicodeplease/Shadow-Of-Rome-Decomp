// Recovered from em42.cpp: em42_damage_down at 0x38dcf0, 624 bytes.
// em42_damage_down

#ifndef RECOVERED_EM42_DAMAGE_DOWN_CPP
#define RECOVERED_EM42_DAMAGE_DOWN_CPP

// Recovered from em42.cpp: em42_damage_down at 0x38dcf0, 624 bytes. The
// em42 enemy knocked down. The first frame turns its neck, clears its
// weapon motion, plays the down voice at its head and picks the down
// motion for the shared state (two of them mark a flag). At frame 27 it
// hits the ground with effect 51 and a screen shake (retail builds a
// position under joint 8 but passes the enemy's own position). When the
// motion ends it leaves the damage state.

#include "include/vu0.h"

class classCHARACTER;
class classEFFECT;
class classEMNPC_CORE;
class classSCREEN_EFFECT;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

struct EM42_SHARE {
    unsigned char _pad_0[0x27];
    unsigned char m27;             // +0x27
    unsigned char m28;             // +0x28
};

class classEMNPC_EX {
public:
    unsigned char _pad_0;
    unsigned char mGroup;                  // +0x001
    unsigned char mId;                     // +0x002
    unsigned char _pad_3[0x90 - 3];
    sceVu0FVECTOR mPos;                    // +0x090
    unsigned char _pad_a0[0xe0 - 0xa0];
    float (*mpMtx)[4][4];                  // +0x0e0
    unsigned char _pad_e4[0x21c - 0xe4];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x4c9 - 0x220];
    signed char mGuard_flag;               // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x738 - 0x4ce];
    unsigned char mEmnpc_rno0;             // +0x738
    unsigned char mEmnpc_rno1;             // +0x739
    unsigned char mEmnpc_rno2;             // +0x73a
    unsigned char mEmnpc_rno3;             // +0x73b
    unsigned char _pad_73c[0x750 - 0x73c];
    short mNeck_adj_flag;                  // +0x750
};

extern EM42_SHARE * DAT_004b1f0c __attribute__((section(".sdata")));
extern classSCREEN_EFFECT DAT_004e6980;

extern "C" void motion_adj_neck_dir(classEMNPC_CORE *, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" void se_call_setid_com(unsigned int, void *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" classEFFECT * Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
extern "C" void quake_on(classSCREEN_EFFECT *, unsigned char, unsigned short, unsigned short, unsigned short);
extern "C" void damage_quit(classEMNPC_CORE *, int);

#define SET_RNO(n) (*(unsigned int *)&pEm->mEmnpc_rno0 = (n))

void em42_damage_down(classEMNPC_EX * pEm)
{
    sceVu0FVECTOR pos;

    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        pEm->mNeck_adj_flag = 1;
        motion_adj_neck_dir((classEMNPC_CORE *)pEm, 9);
        com_wep_ex_motion_set((classCHARACTER *)pEm, 0, 0);
        se_call_setid_com(0x742090c, pEm, pEm->mGroup, pEm->mId, pEm->mpMtx[20][3], 0, 0, 0);
        switch (DAT_004b1f0c->m27) {
        case 0:
            DAT_004b1f0c->m28 = 0;
            pEm->mpMotion_spline->set(2630, 64);
            break;
        case 3:
            DAT_004b1f0c->m28 = 0;
            pEm->mpMotion_spline->set(2630, 64);
            break;
        case 4:
            DAT_004b1f0c->m28 = 1;
            pEm->mpMotion_spline->set(2631, 64);
            break;
        case 1:
            DAT_004b1f0c->m28 = 0;
            pEm->mpMotion_spline->set(2628, 64);
            break;
        case 2:
            DAT_004b1f0c->m28 = 1;
            pEm->mpMotion_spline->set(2629, 64);
            break;
        default:
            DAT_004b1f0c->m28 = 0;
            pEm->mpMotion_spline->set(2628, 64);
            break;
        }
        frame_add_set(pEm->mpMotion_spline, 192, 0);
        break;
    case 1:
        if (frame_no_get(pEm->mpMotion_spline, 0) == 27) {
            sceVu0CopyVector(pos, pEm->mpMtx[8][3]);
            pos[1] = pEm->mPos[1];
            Set_tbl_efc_pos(51, 1, 0x8000, pEm->mPos);
            quake_on(&DAT_004e6980, 0, 0, 1280, 60);
        }
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->mMuteki_flag = 0;
            pEm->mGuard_flag = 0;
            SET_RNO(0x800);
            damage_quit((classEMNPC_CORE *)pEm, 0);
        }
        break;
    }
}

#endif
