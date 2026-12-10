// Recovered from com_attack.cpp: Com_attack_sling at 0x1e0ff0, 844 bytes.
// small clean C

// Com_attack_sling  0x1e0ff0  (844 bytes)
// Sling attack: wind-up motion (2809) looping into the swing (248), then at
// the start of the throw aims by the throw pitch, launches the stone at the
// target from frame 18 (Wp0f_param_set, type 1 for weapon 14) and plays the
// throw out at the pitch's rate. Returns 1 when the motion ends.

#ifndef RECOVERED_COM_ATTACK_SLING_CPP
#define RECOVERED_COM_ATTACK_SLING_CPP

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
    unsigned char _pad_630[156];
    unsigned int m6cc; // +0x6cc
    unsigned char _pad_6d0[8];
    classOBJ_MODEL *m6d8; // +0x6d8
};

extern "C" void com_attack_param_init(classCHARACTER *, int, int);
extern "C" void com_wep_ex_motion_set(classCHARACTER *, int, int);
extern "C" int Dir_value_get(int);
extern "C" void com_motion_rate_set(classCHARACTER *, float, unsigned int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void weapon_throw_dir_set(classCHARACTER *, classOBJ_MODEL *, classWEAPON *, int);
extern "C" void Wp0f_param_set(int, classCHARACTER *, classOBJ_MODEL *);
extern "C" void life_set(classWEAPON *, int, int);

int Com_attack_sling(classCHARACTER *pCom)
{
    classOBJ_MODEL *pObj;
    unsigned int motion1;

    switch (pCom->mCom_attack_rno0) {
    case 0:
        com_attack_param_init(pCom, -1, -1);
        com_wep_ex_motion_set(pCom, 1, 0);
        pCom->mpMotion_spline->set(2809, 64);
        pCom->mCom_attack_rno0++;
        if (pCom->mGroup == 0)
            pCom->m6cc |= 0x200;
    case 1:
        if (pCom->mpMotion_spline->end_check(0)) {
            pCom->mpMotion_spline->set(248, 64);
            pCom->mCom_attack_rno0++;
        }
        pCom->mCondition &= ~0x40000000UL;
        break;
    case 2:
        if (frame_no_get(pCom->mpMotion_spline, 0) != 0)
            break;
        pCom->mCondition |= 0x80000000UL;
        motion1 = (pCom->mDir_x_throw < 2048) ? 239 : 240;
        com_wep_ex_motion_set(pCom, 1, 0);
        pCom->mpMotion_spline->set(1518, pCom->mGroup == 0 ? 0x40 : 0);
        pCom->mpMotion_spline->set(motion1 | 0x500, (pCom->mGroup == 0 ? 0x400 : 0) | 2);
        com_motion_rate_set(pCom, ABS(Dir_value_get(pCom->mDir_x_throw)) / 512.0f, 2);
        pCom->mCom_attack_rno0++;
    case 3:
        if (pCom->mGroup == 0) {
            if (pCom->mCondition & 0x08000000) {
                pObj = pCom->mpTarget2;
            }
            else {
                pObj = pCom->m6d8;
            }
        }
        else {
            pObj = pCom->mpTarget;
        }
        weapon_throw_dir_set(pCom, pObj, pCom->mpWeapon[1], 32);
        if (frame_no_get(pCom->mpMotion_spline, 0) > 17) {
            Wp0f_param_set(pCom->mpWeapon[1]->mId == 14, pCom, pObj);
            life_set(pCom->mpWeapon[1], 0, -1);
            pCom->mCom_attack_rno0++;
        }
    case 4:
        com_motion_rate_set(pCom, ABS(Dir_value_get(pCom->mDir_x_throw)) / 512.0f, 2);
        pCom->mpMotion_spline->end_check(2);
        if (pCom->mpMotion_spline->end_check(0))
            return 1;
        break;
    }
    return 0;
}

#endif
