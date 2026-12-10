// Recovered from em01.cpp: em01_atck_wep_throw at 0x1ab970, 848 bytes.
// group3 clean C

#ifndef RECOVERED_EM01_ATCK_WEP_THROW_CPP
#define RECOVERED_EM01_ATCK_WEP_THROW_CPP

// em01 weapon throw: throws the held weapon along its throw speed vector;
// the release frame depends on the weapon type.

class classOBJ_MODEL;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int mot, int blend);
    unsigned char motion_no_get(unsigned int no);
};
class classWEAPON {
public:
    char pad0[0x4e8];
    unsigned long long m4e8;
};
class classEM_CONTROLLER {
public:
    char pad0[0x631];
    unsigned char mTask_rno1;
    char pad1[0x69c - 0x632];
    classOBJ_MODEL *m69c;
};
class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long long m20;
    char pad1[0x21c - 0x28];
    classMOTION_SPLINE *mpMotion;
    char pad2[0x4ca - 0x220];
    signed char m4ca;
    char pad2a[0x504 - 0x4cb];
    float m504;
    float m508;
    char pad3[0x514 - 0x50c];
    classOBJ_MODEL *m514;
    char pad4[0x51c - 0x518];
    classWEAPON *m51c;
    char pad5[0x7c0 - 0x520];
    unsigned short m7c0;
};

extern "C" float atan2f(float, float);
extern "C" int Dir_value_get(int);
extern "C" void throw_param_set(classWEAPON *, int, classOBJ_MODEL *);
extern "C" void weapon_throw_dir_set(classEMNPC_EX *, classOBJ_MODEL *, classWEAPON *, int);
extern "C" void weapon_throw_spd_set(classEMNPC_EX *, classOBJ_MODEL *, classWEAPON *, float *, float *);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_motion_rate_set(classEMNPC_EX *, float, int);
extern "C" void thread_mask(classEM_CONTROLLER *, int);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, int);
extern "C" void em_com_attack_horming(classEMNPC_EX *, classOBJ_MODEL *, int);
extern "C" void Human_action_end(classEMNPC_EX *, classEM_CONTROLLER *);

#define ABS(x) (((x) < 0) ? -(x) : (x))

void em01_atck_wep_throw(classEMNPC_EX *pEm, classEM_CONTROLLER *pCtrl)
{
    classWEAPON *pWep = pEm->m51c;
    int dir;
    int mot;
    int mot2;
    unsigned int frame;

    if (pWep == 0) {
        Human_action_end(pEm, pCtrl);
        return;
    }
    switch (pCtrl->mTask_rno1) {
    case 0:
        pEm->m20 |= 0x80000000ULL;
        thread_mask(pCtrl, 0);
        weapon_throw_dir_set(pEm, pEm->m514, pEm->m51c, 32);
        weapon_throw_spd_set(pEm, pEm->m514, pWep, &pEm->m504, &pEm->m508);
        dir = (short)(int)(atan2f(pEm->m504, pEm->m508) * 2048.0f / 3.1415927f) & 0xfff;
        if (pEm->m4ca == 0) {
            mot = 61;
            if (dir < 2048) {
                mot2 = 66;
            } else {
                mot2 = 67;
            }
        } else {
            mot = 203;
            if (dir < 2048) {
                mot2 = 198;
            } else {
                mot2 = 204;
            }
        }
        com_wep_ex_motion_set(pEm, 1, 0);
        pEm->mpMotion->set(mot | 0xa00, 64);
        pEm->mpMotion->set(mot2 | 0xa00, 0x402);
        com_motion_rate_set(pEm, (float)ABS(Dir_value_get(dir)) / 512.0f, 2);
        pCtrl->mTask_rno1++;
        break;
    case 1:
        weapon_throw_spd_set(pEm, pEm->m514, pWep, &pEm->m504, &pEm->m508);
        if (pEm->mpMotion->motion_no_get(0) == 61) {
            if ((pWep->m4e8 & 0x3ff) != 3) {
                if ((pWep->m4e8 & 0x7000) == 0x2000) {
                    frame = 28;
                } else {
                    frame = 32;
                }
            } else {
                if ((pWep->m4e8 & 0x7000) == 0x3000) {
                    frame = 35;
                } else {
                    frame = 27;
                }
            }
        } else {
            frame = 26;
        }
        if (frame_no_get(pEm->mpMotion, 0) >= frame) {
            if (pWep != 0) {
                throw_param_set(pWep, 0, pEm->m514);
                pEm->m7c0 = 0;
            }
            pEm->mpMotion->motion_no_get(0);
            pCtrl->mTask_rno1++;
        }
    case 2:
        if (pEm->mpMotion->end_check(2) != 0) {
            frame_add_set(pEm->mpMotion, 0, 0);
            Human_action_end(pEm, pCtrl);
            pCtrl->mTask_rno1++;
        }
        break;
    }
    em_com_attack_horming(pEm, pCtrl->m69c, 64);
    pEm->m20 |= 8ULL << 32;
}

#endif
