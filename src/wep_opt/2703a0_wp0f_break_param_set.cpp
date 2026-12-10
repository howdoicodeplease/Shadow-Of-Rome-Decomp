// Recovered from wep_opt.cpp: wp0f_break_param_set at 0x2703a0, 236 bytes.
// spawns the break control object for weapon 15

#ifndef RECOVERED_WP0F_BREAK_PARAM_SET_CPP
#define RECOVERED_WP0F_BREAK_PARAM_SET_CPP

#include "include/vu0.h"

class classEFFECT;

class classOBJ_MODEL {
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
    classOBJ_MODEL * malloc(unsigned int group, unsigned int id, unsigned int type, unsigned int kind);
};

class classWEAPON {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char mId; // +0x2
    unsigned char _pad_3[141];
    sceVu0FVECTOR mPos; // +0x90
    unsigned char _pad_a0[744];
    int m388; // +0x388
    unsigned char _pad_38c[13];
    signed char mParent_jnt_status_ex; // +0x399
    unsigned char _pad_39a[70];
    signed char mWep_hit_cancel_flag; // +0x3e0
    void status_set(int status);
};

extern classWORK_MAN DAT_004e69e0;

classEFFECT * Set_all_tbl_efc_pos(unsigned short id, unsigned int attr, float * pos);
void se_call_setid_com(unsigned int G_I_T_R, unsigned int dis_id, unsigned char id, unsigned char type, float * Fv, unsigned int flg, signed char Par0, unsigned char Par1);

void wp0f_break_param_set(classWEAPON * pWep)
{
    classOBJ_MODEL * pCtrl;

    if (pWep->mId == 15) {
        if ((pCtrl = DAT_004e69e0.malloc(12, 9, 2, 0)) != 0) {
            sceVu0CopyVector(pCtrl->mPos, pWep->mPos);
            pCtrl->m380 = pWep->m388;
            pCtrl->mTimer0 = 60;
            pCtrl->mTimer1 = 2000;
            pCtrl->m18 = 0;
            pCtrl->m19 = 0;
        }
        Set_all_tbl_efc_pos(48, 1024, pWep->mPos);
    } else {
        Set_all_tbl_efc_pos(47, 1024, pWep->mPos);
    }
    se_call_setid_com(0x17000600, (unsigned int)pWep, pWep->mGroup, pWep->mId, pWep->mPos, 0, 0, 0);
    pWep->mWep_hit_cancel_flag = -1;
    pWep->status_set(9);
    pWep->mParent_jnt_status_ex = 9;
}

#endif
