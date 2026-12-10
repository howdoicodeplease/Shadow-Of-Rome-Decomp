// Recovered from em22.cpp: em22_mount_punch at 0x359cb0, 2204 bytes.
// em22 mount punch state machine; frame_no_get > 24 for sltiu at

// em22_mount_punch at 0x359cb0, 2204 bytes.

#ifndef RECOVERED_EM22_MOUNT_PUNCH_CPP
#define RECOVERED_EM22_MOUNT_PUNCH_CPP

#include "include/vu0.h"

class classCAMERA_CTRL;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x20];
    unsigned long mCondition1;      // +0x20
    unsigned char _pad_28[8];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x90 - 0x38];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x665 - 0xb4];
    signed char mCom_damage_type;   // +0x665
};

struct EM22_FREE {
    unsigned char _pad_0[0x12];
    short mDir;                     // +0x12
    unsigned char _pad_14[4];
    unsigned char m18;              // +0x18
    unsigned char m19;              // +0x19
    unsigned char _pad_1a[2];
    unsigned char m1c;              // +0x1c
    unsigned char m1d;              // +0x1d
    unsigned char m1e;              // +0x1e
    unsigned char _pad_1f[4];
    unsigned char m23;              // +0x23
    unsigned char _pad_24[0x2c - 0x24];
    unsigned char m2c;              // +0x2c
    unsigned char _pad_2d[0x35 - 0x2d];
    unsigned char m35;              // +0x35
    unsigned char _pad_36;
    unsigned char m37;              // +0x37
    unsigned char m38;              // +0x38
    unsigned char m39;              // +0x39
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[1];
    unsigned char mGroup;           // +0x1
    unsigned char _pad_2[0x16 - 2];
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x90 - 0x18];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    int mTimer0;                    // +0x270
    unsigned char _pad_274[0x4c9 - 0x274];
    signed char mGuard_flag;        // +0x4c9
    unsigned char _pad_4ca[3];
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x514 - 0x4ce];
    classCHARACTER *mpTarget;       // +0x514
    unsigned char _pad_518[0x651 - 0x518];
    signed char mCom_attack_tame_flag; // +0x651
    unsigned char _pad_652[0x739 - 0x652];
    unsigned char mEmnpc_rno1;      // +0x739
    unsigned char _pad_73a[0x9a0 - 0x73a];
    EM22_FREE mFree;                // +0x9a0
};

extern char DAT_00523230 __attribute__((section(".data")));
extern "C" unsigned int DAT_004be564;

extern "C" float sqrtf(float);
extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" int aux_control_start(classCHARACTER *, classEMNPC_EX *, void *, unsigned int, int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" int aux_control_end(classCAMERA_CTRL *);
extern "C" void frame_add_set(classMOTION_SPLINE *, int, unsigned int);
extern "C" int FUN_00269370(classCAMERA_CTRL *, float, unsigned char);
extern "C" unsigned char em22_camera_ctrl(classEMNPC_EX *, unsigned short, float);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" unsigned int em22_pl_ctrl02(classCHARACTER *);

#define CAMERA ((classCAMERA_CTRL *)&DAT_00523230)
#define ABS(x) ((x) < 0 ? -(x) : (x))

static inline void em22_battle_mode_set(classEMNPC_EX * pEm, int no)
{
    EM22_FREE * pFree = &pEm->mFree;

    pEm->mRno2 = no;
    pEm->mRno3 = 0;
    pEm->mEmnpc_rno1 = 0;
    pEm->mGuard_flag = 0;
    pFree->m2c = 0;
    pFree->m35 = 0;
    if (pEm->mMuteki_flag < 0) {
        pEm->mMuteki_flag = 1;
    }
    if (pFree->m38) {
        pFree->m38--;
    }
    if (pFree->m39) {
        pFree->m39--;
    }
}

unsigned char em22_mount_punch(classEMNPC_EX * pEm)
{
    EM22_FREE * pFree;
    classCHARACTER * pChr;
    float dist;
    short dir;
    unsigned char adj_flag;

    pChr = pEm->mpTarget;
    pFree = &pEm->mFree;
    if (pChr) {
        if (!(pEm->mGroup == 0 || pEm->mGroup == 2)) {
            return 1;
        }
    } else {
        return 1;
    }
    adj_flag = 1;
    switch (pEm->mRno3) {
    case 0:
        pFree->m37 = 0;
        pFree->m19 = 0;
        pFree->m23 = 1;
        if (pEm->mRno2 == 25) {
            pEm->mpMotion->set(2610, 64);
            pEm->mRno3++;
        } else {
            pEm->mpMotion->set(2562, 64);
            pEm->mRno3 = 3;
        }
        com_attack_param_init(pEm, 0, 2);
        pEm->mCom_attack_tame_flag = 1;
        pEm->mTimer0 = 60;
        if (pEm->mRno2 == 27) {
            pEm->mRno3 = 3;
            return 0;
        }
    case 1:
        if (pEm->mTimer0) {
            pEm->mTimer0--;
        } else {
            pEm->mRno3 = 60;
            return 0;
        }
        if (pEm->mpTarget->mCondition2 & 0x100000000) {
            if (!pChr->mCom_damage_type) {
                dir = ABS(pEm->mDir_y - pEm->mpTarget->mDir_y);
                if (dir > 2048) dir = 4096 - dir;
                if (ABS(pFree->mDir) < 400 && dir > 1792) {
                    pEm->mTimer0 = 60;
                    pEm->mRno3++;
                }
            } else {
                em22_battle_mode_set(pEm, 35);
                return 0;
            }
        }
    case 2:
        adj_flag = 0;
        if (pEm->mTimer0) {
            pEm->mTimer0--;
        } else {
            return 1;
        }
        dist = sqrtf((pChr->mPos[0] - pEm->mPos[0]) * (pChr->mPos[0] - pEm->mPos[0])
                   + (pChr->mPos[2] - pEm->mPos[2]) * (pChr->mPos[2] - pEm->mPos[2]));
        if (pEm->mpTarget->mCondition2 & 0x100000000) {
            if (dist < 150.0f) {
                pEm->mRno3++;
            }
        } else {
            return 1;
        }
        break;
    case 3:
        adj_flag = 0;
        if (pEm->mTimer0) {
            if (!(DAT_004be564 & 0x800)
                && !aux_control_start(pChr, pEm, (void *)em22_pl_ctrl02, 0, -1)) {
                pFree->m1c = 1;
                pFree->m1e = 1;
                se_call(0x3222090b, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
                if (pEm->mRno2 == 25) {
                    pEm->mpMotion->set(2628, 64);
                    pFree->m18 = 0;
                    pEm->mRno3 = 10;
                } else {
                    se_call(0x362f0600, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
                    pEm->mpMotion->set(2631, 64);
                    pFree->m18 = 1;
                    pEm->mRno3 = 10;
                }
                pEm->mTimer0 = 60;
            }
            pEm->mTimer0--;
        } else {
            return 1;
        }
        break;
    case 10:
        if (!pFree->m1e) {
            if (pFree->m1d) {
                aux_control_end(CAMERA);
                pFree->m1d = 0;
            }
            return 1;
        }
        if (pEm->mTimer0) {
            pEm->mTimer0--;
        } else {
            em22_battle_mode_set(pEm, 5);
            return 0;
        }
        if (pEm->mpMotion->end_check(0)) {
            frame_add_set(pEm->mpMotion, 0, 0);
        }
        switch (pFree->m18) {
        case 16:
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->mRno3 = 30;
            break;
        case 17:
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->mRno3 = 40;
            break;
        }
        break;
    case 30:
        if (FUN_00269370(CAMERA, 1.0f, 0) == 1) {
            pFree->m1d = 1;
            if (!em22_camera_ctrl(pEm, 12, 1.0f)) {
                pFree->m1d = 0;
                aux_control_end(CAMERA);
            }
        }
        pEm->mpMotion->set(2629, 64);
        pEm->mRno3++;
    case 31:
        if (!pFree->m1e) {
            if (pFree->m1d) {
                aux_control_end(CAMERA);
                pFree->m1d = 0;
            }
            return 1;
        }
        pEm->mpMotion->end_check(0);
        if (pFree->m18 == 17) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->mRno3 = 40;
        }
        if (!(pEm->mpTarget->mCondition1 & 0x20000000000000)) {
            frame_add_set(pEm->mpMotion, 0, 0);
            pEm->mRno3 = 50;
        }
        break;
    case 40:
        if (pFree->m1d) {
            aux_control_end(CAMERA);
            pFree->m1d = 0;
        }
        pEm->mpMotion->set(2637, 64);
        pEm->mRno3++;
        break;
    case 41:
        if (frame_no_get(pEm->mpMotion, 0) > 24) {
            se_call(0x0522090b, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
            pEm->mRno3++;
        }
    case 42:
        if (pEm->mpMotion->end_check(0)) {
            pEm->mpMotion->set(2672, 64);
            pEm->mRno3++;
        }
        break;
    case 43:
        if (pEm->mpMotion->end_check(0)) {
            return 1;
        }
        break;
    case 50:
        if (pFree->m1d) {
            aux_control_end(CAMERA);
        }
        pEm->mpMotion->set(2560, 192);
        pEm->mRno3++;
        break;
    case 51:
        if (pEm->mpMotion->end_check(0)) {
            return 1;
        }
        break;
    case 60:
        if (pEm->mpMotion->end_check(0)) {
            return 1;
        }
        break;
    }
    if (adj_flag) {
        pFree->m1c = 1;
    } else {
        pFree->m1c = 0;
    }
    return 0;
}

#endif
