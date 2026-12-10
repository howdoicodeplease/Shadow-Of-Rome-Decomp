// Recovered from wep_opt.cpp: wp07_prog_break at 0x2734a0, 308 bytes.
// break effect runs on every path except a detached weapon

#ifndef RECOVERED_WP07_PROG_BREAK_CPP
#define RECOVERED_WP07_PROG_BREAK_CPP

#include "include/vu0.h"

class classEFFECT;

class classCTRL {
public:
    unsigned char _pad_0[24];
    unsigned char m18; // +0x18
    unsigned char m19; // +0x19
    unsigned char _pad_1a[118];
    sceVu0FVECTOR mPos; // +0x90
    unsigned char _pad_a0[464];
    short mTimer0; // +0x270
    short mTimer1; // +0x272
    unsigned char _pad_274[268];
    int m380; // +0x380
};

class classWORK_MAN {
public:
    classCTRL * malloc(unsigned int group, unsigned int id, unsigned int type, unsigned int kind);
};

class classWEAPON_MAN {
public:
    int wep_break_area_in_check(float * pos);
};

class classWEAPON {
public:
    unsigned char mBe_flag; // +0x0
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[141];
    sceVu0FVECTOR mPos; // +0x90
    unsigned char _pad_a0[744];
    int m388; // +0x388
    unsigned char _pad_38c[12];
    signed char mParent_jnt_status_old; // +0x398
    unsigned char _pad_399[383];
    signed char mThrow_out_flag; // +0x518
};

extern classWEAPON_MAN DAT_005558d0;
extern classWORK_MAN DAT_004e69e0;

void se_call_setid_com(unsigned int G_I_T_R, unsigned int dis_id, unsigned char id, unsigned char type, float * Fv, unsigned int flg, signed char Par0, unsigned char Par1);
unsigned int Set_splash_oil(float * pos, unsigned short radius, unsigned char kind);
classEFFECT * Set_all_tbl_efc_pos(unsigned short id, unsigned int attr, float * pos);

void wp07_prog_break(classWEAPON * pWep)
{
    classCTRL * pCtrl;

    if (pWep->mParent_jnt_status_old != 9) {
        if (pWep->mId != 8) {
            if (pWep->mThrow_out_flag == 0) {
                if (DAT_005558d0.wep_break_area_in_check(pWep->mPos) == 0) {
                    if ((pCtrl = DAT_004e69e0.malloc(12, 9, 2, 0)) != 0) {
                        sceVu0CopyVector(pCtrl->mPos, pWep->mPos);
                        pCtrl->m380 = pWep->m388;
                        pCtrl->mTimer0 = 120;
                        pCtrl->m18 = 0;
                        if (pWep->mId != 44) {
                            pCtrl->mTimer1 = 3000;
                            pCtrl->m19 = 0;
                        } else {
                            pCtrl->mTimer1 = 180;
                            pCtrl->m19 = 1;
                            pWep->mBe_flag |= 0x10;
                            se_call_setid_com(0x82f0600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
                        }
                        Set_splash_oil(pCtrl->mPos, pCtrl->mTimer0 * 2, pCtrl->m18);
                    }
                }
            }
        }
        Set_all_tbl_efc_pos(43, 1024, pWep->mPos);
    }
}

#endif
