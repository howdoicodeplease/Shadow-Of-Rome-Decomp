// Recovered from em2e.cpp: em2e_action_bow_wait at 0x373ef0, 1168 bytes.
// big10 clean C

#ifndef RECOVERED_EM2E_ACTION_BOW_WAIT_CPP
#define RECOVERED_EM2E_ACTION_BOW_WAIT_CPP

// Recovered from em2e.cpp: em2e_action_bow_wait at 0x373ef0.
#ifndef RECOVERED_em2e_action_bow_wait_CPP
#define RECOVERED_em2e_action_bow_wait_CPP

class classOBJ_MODEL;
class classWEAPON;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void set(int mot, int blend);
};

struct EM2E_FREE {
    unsigned char _pad_0[0x31];
    unsigned char m31;              // +0x31
    unsigned char _pad_32[0x11];
    unsigned char m43;              // +0x43
};

class classEMNPC_EX {
public:
    char pad0[0x17];
    unsigned char mRno3;            // +0x17
    char pad18[8];
    unsigned long long m20;         // +0x20
    char pad28[0x90 - 0x28];
    float m90;                      // +0x90
    float m94;
    float m98;                      // +0x98
    char pad9c[0xb2 - 0x9c];
    short mb2;                      // +0xb2
    char padb4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad220[0x270 - 0x220];
    short mTimer0;                  // +0x270
    char pad272[0x380 - 0x272];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    char pad384[0x4ca - 0x384];
    signed char m4ca;               // +0x4ca
    char pad4cb;
    signed char m4cc;               // +0x4cc
    char pad4cd[0x50c - 0x4cd];
    short m50c;                     // +0x50c
    char pad50e[0x514 - 0x50e];
    classEMNPC_EX *mpTarget;        // +0x514
    char pad518[0x520 - 0x518];
    classWEAPON *m520;              // +0x520
    char pad524[0x5d6 - 0x524];
    signed char mArrow_num;         // +0x5d6
    char pad5d7[0x9a0 - 0x5d7];
    EM2E_FREE mFree;                // +0x9a0
};

extern unsigned int DAT_004ec270;

#define RAND() (DAT_004ec270 = ((DAT_004ec270 << 1) + (DAT_004ec270 >> 31) + 1) ^ 0x873ca9e5u)

extern "C" {
int Dir_get(float, float, float, float);
int Dir_move(short *, short, int);
int Dir_value_get(int);
void com_attack_init(classEMNPC_EX *, int, int, int);
int com_attack_move(classEMNPC_EX *);
void com_motion_rate_set(classEMNPC_EX *, float, unsigned int);
int com_wep_ex_motion_calc(classEMNPC_EX *, int);
void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
void com_wep_motion_set(classEMNPC_EX *);
void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
unsigned char motion_no_get(classMOTION_SPLINE *, unsigned int);
void weapon_throw_dir_set(classEMNPC_EX *, classEMNPC_EX *, classWEAPON *, int);
void em2e_set_action(classEMNPC_EX *, unsigned char);
void se_call(unsigned int, classEMNPC_EX *, float *, unsigned int, signed char, unsigned char);
}

#define ABS(x) (((x) < 0) ? -(x) : (x))

void em2e_action_bow_wait(classEMNPC_EX *pEm)
{
    int sub;
    classEMNPC_EX *pTarget = pEm->mpTarget;
    classEMNPC_EX *pTarget_b = pEm->mpTarget;
    EM2E_FREE *pFree = &pEm->mFree;
    int mot;
    unsigned int id;

    switch (pEm->mRno3) {
    case 0:
        pFree->m31 = 0;
        if (pEm->m4cc < 2) {
            com_attack_init(pEm, 30, 4, 0);
            if (com_attack_move(pEm)) {
                frame_add_set(pEm->mpMotion, 0, 0);
            }
            if (pEm->mLife > pEm->mLife_max / 2) {
                pEm->mTimer0 = 120;
            } else {
                pEm->mTimer0 = 90;
            }
            if (pFree->m43) {
                id = 0x1e2e090a;
                if (RAND() % 3) {
                    pFree->m43 = 0;
                }
            } else {
                id = 0x2f2e090c;
                pFree->m43 = 1;
            }
            se_call(id, pEm, &pEm->m90, 0, 0, 0);
            pEm->mRno3++;
            break;
        }
        switch (pEm->m4cc) {
        case 1:
            mot = 238;
            break;
        case 2:
            mot = motion_no_get(pEm->mpMotion, 0);
            if (mot != 238) {
                mot = 248;
            } else {
                frame_add_set(pEm->mpMotion, 256, 0);
            }
            break;
        case 3:
            mot = 245;
            break;
        default:
            if (pEm->m4ca != 0) {
                mot = 195;
            } else {
                mot = 48;
            }
            break;
        }
        com_wep_motion_set(pEm);
        com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
        pEm->mpMotion->set(mot | 0xa00, 16);
    case 1:
        if (pEm->m4cc > 0) {
            if (pTarget != 0) {
                weapon_throw_dir_set(pEm, pTarget_b, pEm->m520, 32);
            }
            if (pEm->m4cc != 3 && pEm->mpMotion->end_check(0)) {
                pEm->mArrow_num--;
                mot = 245;
                pEm->m4cc = 3;
            } else {
                mot = motion_no_get(pEm->mpMotion, 0);
            }
            switch (mot) {
            case 238:
                if (pEm->m50c < 2048) {
                    sub = 239;
                } else {
                    sub = 240;
                }
                break;
            case 248:
                if (pEm->m50c < 2048) {
                    sub = 249;
                } else {
                    sub = 250;
                }
                break;
            case 245:
                if (pEm->m50c < 2048) {
                    sub = 251;
                } else {
                    sub = 252;
                }
                break;
            }
            com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
            pEm->mpMotion->set(mot, 16);
            pEm->mpMotion->set(sub | (frame_no_get(pEm->mpMotion, 0) << 16), 2);
            com_motion_rate_set(pEm, (float)ABS(Dir_value_get(pEm->m50c)) / 512.0f, 2);
            if (pEm->mTimer0) {
                pEm->mTimer0--;
            } else {
                em2e_set_action(pEm, 38);
            }
        }
        break;
    case 2:
        break;
    }
    if (pEm->mpTarget) {
        Dir_move(&pEm->mb2, (short)Dir_get(pEm->m90, pEm->m98, pEm->mpTarget->m90, pEm->mpTarget->m98), 128);
    }
    pEm->m20 |= 0x4000001;
}

#endif

#endif
