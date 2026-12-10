// Recovered from com_attack.cpp: Com_attack_bow at 0x1e1470, 1576 bytes.
// fable2 clean C

// Recovered from com_attack.cpp: Com_attack_bow at 0x1e1470, 1576 bytes.
// Bow attack: draws (com_attack_bow_sub00), nocks an arrow, aims at the
// target, and after the shot either reloads for the next arrow or lowers
// the bow.

#ifndef RECOVERED_COM_ATTACK_BOW_CPP
#define RECOVERED_COM_ATTACK_BOW_CPP

#define ABS(x) (((x) < 0) ? -(x) : (x))

class classITEM_DISP;
class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(unsigned int motion, unsigned int attr);
};

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId; // +0x2
    unsigned char _pad_3[914];
    signed char m395; // +0x395
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup; // +0x1
    unsigned char _pad_2[30];
    unsigned long mCondition; // +0x20
    unsigned char _pad_28[500];
    classMOTION_SPLINE *mpMotion_spline; // +0x21c
    unsigned char _pad_220[684];
    signed char m4cc; // +0x4cc
    unsigned char _pad_4cd[63];
    short mDir_x_throw; // +0x50c
    unsigned char _pad_50e[6];
    classOBJ_MODEL *mpTarget; // +0x514
    classOBJ_MODEL *mpTarget2; // +0x518
    classWEAPON *mpWeapon[4]; // +0x51c
    unsigned char _pad_52c[170];
    signed char m5d6; // +0x5d6
    unsigned char _pad_5d7[74];
    signed char mCom_attack_type; // +0x621
    unsigned char _pad_622[2];
    signed char mCom_attack_rno0; // +0x624
    unsigned char _pad_625[7];
    unsigned int m62c; // +0x62c
    unsigned char _pad_630[150];
    unsigned char m6c6; // +0x6c6
    unsigned char _pad_6c7[17];
    classOBJ_MODEL *m6d8; // +0x6d8
};

extern classITEM_DISP DAT_004ff610;

extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" int Dir_value_get(int);
extern "C" void com_motion_rate_set(classCHARACTER *, float, unsigned int);
extern "C" void Wp0b_param_set(int, classCHARACTER *);
extern "C" void com_attack_bow_sub00(classCHARACTER *);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" void motion_id_set(classWEAPON *, int);
extern "C" void get_item(classITEM_DISP *, unsigned int, classWEAPON *);
extern "C" void weapon_throw_dir_set(classCHARACTER *, classOBJ_MODEL *, classWEAPON *, int);
extern "C" int Com_attack_combo_ck(classCHARACTER *, int, unsigned int, int, int, int);

int Com_attack_bow(classCHARACTER *pCom)
{
    classWEAPON *pWep = pCom->mpWeapon[1];
    int next = 0;
    unsigned int motion;
    classWEAPON *pArrow;
    classOBJ_MODEL *pTarget;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        com_attack_param_init(pCom, -1, -1);
        if (pCom->m4cc == 3) {
            pCom->mCondition |= 0x80000000UL;
            if (pCom->m5d6 > 0) {
                pCom->m4cc = 1;
            }
            else {
                pCom->m4cc = -1;
            }
            motion = (pCom->mDir_x_throw < 2048) ? 254 : 255;
            com_wep_ex_motion_set(pCom, 1, 0);
            pCom->mpMotion_spline->set(1533, pCom->mGroup == 0 ? 0x40 : 0);
            pCom->mpMotion_spline->set(motion | 0x500, (pCom->mGroup == 0 ? 0x400 : 0) | 2);
            com_motion_rate_set(pCom, ABS(Dir_value_get(pCom->mDir_x_throw)) / 512.0f, 2);
            if (pWep->mId == 12) {
                Wp0b_param_set(0, pCom);
            }
            else if (pWep->mId == 36) {
                Wp0b_param_set(1, pCom);
            }
            else if (pWep->mId == 252) {
                Wp0b_param_set(3, pCom);
            }
            else if (pCom->mGroup == 0) {
                Wp0b_param_set(1, pCom);
            }
            else {
                Wp0b_param_set(pCom->mCom_attack_type, pCom);
            }
            pCom->mCom_attack_rno0 = 5;
            break;
        }
        pCom->mCom_attack_rno0++;
    case 1:
        com_attack_bow_sub00(pCom);
        if (frame_no_get(pCom->mpMotion_spline, 0) >= 8) {
            pArrow = pCom->mpWeapon[0];
            if (pArrow != 0) {
                motion_id_set(pArrow, -1);
                pArrow->m395 = 2;
                get_item(&DAT_004ff610, pArrow->mId | 0x20200000, pArrow);
            }
            pCom->mCom_attack_rno0++;
        }
        pCom->mCondition |= 0x0002000000000000UL;
        break;
    case 2:
        pCom->mCondition |= 0x80000000UL;
        pCom->m4cc = 2;
        pCom->m5d6--;
        pCom->mCom_attack_rno0++;
    case 3:
        com_attack_bow_sub00(pCom);
    case 4:
        if (pCom->mGroup == 0) {
            if (pCom->mCondition & 0x08000000) {
                pTarget = pCom->mpTarget2;
            }
            else {
                pTarget = pCom->m6d8;
            }
        }
        else {
            pTarget = pCom->mpTarget;
        }
        weapon_throw_dir_set(pCom, pTarget, pWep, 32);
        if (pCom->mpMotion_spline->end_check(0)) {
            frame_add_set(pCom->mpMotion_spline, 0, 0);
            pCom->m4cc = 3;
            pCom->mCom_attack_rno0 = 0;
        }
        break;
    case 5:
        Com_attack_combo_ck(pCom, 1, 0x40000, 4, 255, -1);
        pCom->mpMotion_spline->end_check(2);
        if (pCom->mpMotion_spline->end_check(0)) {
            motion = (pCom->mDir_x_throw < 2048) ? 234 : 235;
            com_wep_ex_motion_set(pCom, 1, 0);
            pCom->mpMotion_spline->set(233, pCom->mGroup == 0 ? 0x40 : 0);
            pCom->mpMotion_spline->set(motion, (pCom->mGroup == 0 ? 0x400 : 0) | 2);
            com_motion_rate_set(pCom, ABS(Dir_value_get(pCom->mDir_x_throw)) / 512.0f, 2);
            if (pCom->mGroup == 0) {
                if (pCom->m6c6 != 0 && pCom->m4cc > 0) {
                    next = 1;
                }
            }
            else {
                if ((pCom->m62c & 0x10000) && pCom->m4cc > 0) {
                    next = 1;
                }
            }
            if (next) {
                pCom->mCom_attack_rno0++;
            }
            else {
                return 1;
            }
        }
        break;
    case 6:
        pCom->mpMotion_spline->end_check(2);
        if (pCom->mpMotion_spline->end_check(0)) {
            motion = (pCom->mDir_x_throw < 2048) ? 249 : 250;
            com_wep_ex_motion_set(pCom, 1, 0);
            pCom->mpMotion_spline->set(248, pCom->mGroup == 0 ? 0x40 : 0);
            pCom->mpMotion_spline->set(motion, (pCom->mGroup == 0 ? 0x400 : 0) | 2);
            com_motion_rate_set(pCom, ABS(Dir_value_get(pCom->mDir_x_throw)) / 512.0f, 2);
            pCom->m4cc = 2;
            pCom->m5d6--;
            if (pCom->mGroup == 0 && pCom->m6c6 != 0) {
                pCom->m6c6 = 0;
                pCom->mCom_attack_rno0 = 4;
            }
            else {
                return 1;
            }
        }
        break;
    }
    return 0;
}

#endif
