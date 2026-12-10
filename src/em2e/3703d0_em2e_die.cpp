// Recovered from em2e.cpp: em2e_die at 0x3703d0, 1588 bytes.
// fable2 clean C

// Recovered from em2e.cpp: em2e_die at 0x3703d0, 1588 bytes.
// Death state of em2e: drop the weapon, pick the death by damage kind (blown
// away, finished off, or the kneeling collapse), run the death camera, then
// bleed, wait and hand the body to the dead list.

#ifndef RECOVERED_EM2E_DIE_CPP
#define RECOVERED_EM2E_DIE_CPP

class classWEAPON;
class classKILL_MAN;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classAUX_CAMERA {
public:
    unsigned char _pad_0[0x174];
    unsigned int m174;                     // +0x174
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x380];
    short mLife_max;                       // +0x380
};

struct EM2E_FREE {
    unsigned char _pad_0[0x36];
    unsigned char m36;                     // +0x36
    unsigned char m37;                     // +0x37
    unsigned char _pad_38[0x4c - 0x38];
    unsigned char m4c;                     // +0x4c
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;                  // +0x001
    unsigned char mId;                     // +0x002
    unsigned char _pad_3[0x16 - 3];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[0x30 - 0x18];
    unsigned long m30;                     // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0x21c - 0xa0];
    classMOTION_SPLINE * mpMotion;         // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mTimer0;                         // +0x270
    unsigned char _pad_272[0x3a6 - 0x272];
    short m3a6;                            // +0x3a6
    unsigned char _pad_3a8[0x4cd - 0x3a8];
    signed char mMuteki_flag;              // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x544 - 0x524];
    classCHARACTER * mp544;                // +0x544
    unsigned char _pad_548[0x71e - 0x548];
    unsigned char m71e;                    // +0x71e
    unsigned char _pad_71f[0x9a0 - 0x71f];
    EM2E_FREE mFree;                       // +0x9a0
};

extern classAUX_CAMERA DAT_00523230;
extern classKILL_MAN DAT_004e7ce0;

extern "C" void throw_param_set(classWEAPON *, int, int);
extern "C" void se_call_setid_com(unsigned int, unsigned int, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void life_set(classCHARACTER *, int, int);
extern "C" int aux_control_start(classAUX_CAMERA *, int, float);
extern "C" int em2e_camera_ctrl(classEMNPC_EX *, int, float);
extern "C" void aux_control_end(classAUX_CAMERA *);
extern "C" int com_damage_move(classEMNPC_EX *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
extern "C" void Set_SOR_Dead_blood(classEMNPC_EX *, int);
extern "C" void kill_set(classKILL_MAN *, classEMNPC_EX *);
extern "C" void dead_start(classEMNPC_EX *);

static inline void em2e_die_voice(classEMNPC_EX *pEm)
{
    if (!(pEm->m3a6 & 0x8000)) {
        se_call_setid_com(0x100090f, (unsigned int)pEm, pEm->mGroup, pEm->mId, pEm->mPos, 0, 0, 0);
        pEm->m3a6 |= 0x8000;
    }
}

static inline void em2e_die_camera(classEMNPC_EX *pEm, EM2E_FREE *pFree)
{
    if (pFree->m37) {
        if (em2e_camera_ctrl(pEm, 2, 1.0f) == 0) {
            aux_control_end(&DAT_00523230);
            pFree->m37 = 0;
        }
    }
}

static inline unsigned char em2e_down_motion_ck(classEMNPC_EX *pEm, unsigned char *pType)
{
    *pType = 1;
    switch (motion_no_get(pEm->mpMotion, 0)) {
    case 121:
    case 120:
    case 119:
        *pType = 0;
    case 128:
    case 142:
    case 133:
    case 131:
    case 135:
    case 117:
    case 115:
    case 137:
    case 211:
    case 153:
        return 1;
    case 123:
    case 124:
    case 122:
        *pType = 0;
    default:
        break;
    }
    return 0;
}

void em2e_die(classEMNPC_EX *pEm)
{
    EM2E_FREE *pFree = &pEm->mFree;
    unsigned char flag;
    unsigned char type;

    pEm->m30 |= 0x400000000UL;
    switch (pEm->mRno2) {
    case 0:
        flag = 0;
        if (pEm->mpWeapon[1]) {
            throw_param_set(pEm->mpWeapon[1], -1, 0);
        }
        else if (pEm->mpWeapon[0]) {
            throw_param_set(pEm->mpWeapon[0], -1, 0);
        }
        pEm->mMuteki_flag = -1;
        if (pFree->m4c) {
            flag = 1;
            pEm->mRno2 = 10;
        }
        else if (pEm->m71e == 3) {
            em2e_die_voice(pEm);
            if (em2e_down_motion_ck(pEm, &type)) {
                if (!type) {
                    pEm->mpMotion->set(2693, 0x40000);
                }
            }
            else {
                if (!type) {
                    pEm->mpMotion->set(2701, 0x40000);
                }
            }
            pEm->mRno2 = 30;
        }
        else {
            if (pEm->mp544) {
                life_set(pEm->mp544, 0, -pEm->mp544->mLife_max);
            }
            pEm->mRno2 = 20;
            flag = 1;
        }
        if (flag) {
            if (aux_control_start(&DAT_00523230, 0, 1.0f) == 1) {
                pFree->m37 = 1;
            }
            em2e_die_camera(pEm, pFree);
        }
        pEm->mRno3 = 0;
        break;
    case 10:
        if (com_damage_move(pEm)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->mRno2 = 30;
            pEm->mRno3 = 0;
        }
        em2e_die_camera(pEm, pFree);
        break;
    case 20:
        if (pFree->m37 && (DAT_00523230.m174 & 4)) {
            aux_control_end(&DAT_00523230);
            pFree->m37 = 0;
        }
        switch (pEm->mRno3) {
        case 0:
            com_wep_ex_motion_set(pEm, 4, 111);
            pEm->mpMotion->set(7892, 64);
            em2e_die_voice(pEm);
            pEm->mRno3++;
            break;
        case 1:
            if (frame_no_get(pEm->mpMotion, 0) > 174) {
                se_call(0x32e090b, pEm, pEm->mPos, 0, 0, 0);
                pEm->mRno3++;
            }
        case 2:
            if (pEm->mpMotion->end_check(0)) {
                frame_add_set(pEm->mpMotion, 0, 0);
                pEm->mRno2 = 30;
                pEm->mRno3 = 0;
            }
            break;
        }
        break;
    case 30:
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->mRno2++;
        }
    case 31:
        switch (pEm->mRno3) {
        case 0:
            if (pFree->m37) {
                pEm->mRno3 = 2;
                pEm->mTimer0 = 0;
            }
            else {
                pEm->mRno3 = 2;
                pEm->mTimer0 = 60;
            }
            if (pEm->m71e != 4) {
                Set_SOR_Dead_blood(pEm, 0);
            }
            break;
        case 1:
            if (pFree->m36) {
                pFree->m36--;
            }
            else {
                pEm->mTimer0 = 120;
                pEm->mRno3++;
            }
            break;
        case 2:
            if (pFree->m37) {
                em2e_camera_ctrl(pEm, 2, 0.1f);
                aux_control_end(&DAT_00523230);
                pFree->m37 = 0;
            }
            pEm->mRno3++;
        case 3:
            if (pEm->mTimer0) {
                pEm->mTimer0--;
            }
            else {
                kill_set(&DAT_004e7ce0, pEm);
                pEm->mMuteki_flag = 1;
                dead_start(pEm);
            }
            break;
        }
        break;
    }
}

#endif
