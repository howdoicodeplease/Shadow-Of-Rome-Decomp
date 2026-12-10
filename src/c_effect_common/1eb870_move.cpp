// Recovered from c_effect_common.cpp: move at 0x1eb870, 1248 bytes.

#ifndef RECOVERED_MOVE_CPP
#define RECOVERED_MOVE_CPP

// Recovered from c_effect_common.cpp: classEFC_SYS_COMMON::move at 0x1eb870, 1248 bytes.
// Steps every live effect work once a frame. Works marked for closing are
// closed; the rest run their move function (unless the system is stopped),
// step their animation table and integrate position/velocity, once or
// mSlow_loop_num times for slow works. The draw-off bit is then refreshed
// from the entry-off attribute, and the system timer advances.

#ifndef RECOVERED_C_EFFECT_COMMON_1EB870_MOVE_CPP
#define RECOVERED_C_EFFECT_COMMON_1EB870_MOVE_CPP

#include "include/vu0.h"

extern unsigned int DAT_004ea170;

struct EFC_ANM_TBL {
    unsigned char mNo;
    unsigned char mSub;
    unsigned char mTime;        // +0x2
    unsigned char mFlag;        // +0x3
};

class classEFC_WORK {
public:
    unsigned char _pad_0[4];
    unsigned int mAttr;                         // +0x4
    unsigned char _pad_8[4];
    classEFC_WORK * mpNext;                     // +0xc
    unsigned short mStatus;                     // +0x10
    unsigned char _pad_12[10];
    EFC_ANM_TBL * mpAnm;                        // +0x1c
    unsigned char _pad_20[10];
    unsigned char mAnm_time;                    // +0x2a
    unsigned char _pad_2b[5];
    void (*mpMove)(classEFC_WORK *);            // +0x30
    unsigned char _pad_34[27];
    unsigned char mDisp_flag;                   // +0x4f
    sceVu0FVECTOR mPos;                         // +0x50
    sceVu0FVECTOR mOld_pos;                     // +0x60
    sceVu0FVECTOR mSpd;                         // +0x70
    sceVu0FVECTOR mAcc;                         // +0x80
};

class classEFC_SYS_COMMON {
public:
    unsigned char _pad_0[8];
    unsigned int mEntry_off_attr; // +0x8
    unsigned int mPass_attr; // +0xc
    unsigned char _pad_10[4];
    unsigned char mSlow_loop_num; // +0x14
    unsigned char _pad_15[11];
    unsigned int mSystem_timer; // +0x20
    unsigned char _pad_24[28];
    sceVu0FVECTOR mSpd_add; // +0x40
    sceVu0FVECTOR mAcc_add; // +0x50
    classEFC_WORK * mpTop; // +0x60
    classEFC_WORK * close(classEFC_WORK *);
    void move(unsigned int Stop_flag);
};

static inline int anm_step(classEFC_WORK * pEw)
{
    if (--pEw->mAnm_time == 0) {
        pEw->mpAnm++;
        EFC_ANM_TBL * pAnm = pEw->mpAnm;
        if (pAnm->mTime == 0) {
            return 0;
        }
        if (pAnm->mFlag & 0x10) {
            pEw->mpAnm = pAnm - pAnm->mTime;
            pEw->mAnm_time = pEw->mpAnm->mTime;
        } else {
            pEw->mAnm_time = pAnm->mTime;
        }
    }
    return 1;
}

void classEFC_SYS_COMMON::move(unsigned int Stop_flag)
{
    classEFC_WORK * pEw;
    unsigned int stop_flag;
    unsigned int forced_move_flag;
    unsigned int slow_close_flag;
    unsigned int slow_loop_ctr;

    pEw = mpTop;
    stop_flag = (DAT_004ea170 & 0x10000000) ? 1 : Stop_flag;
    forced_move_flag = 0;

    while (pEw) {
        if (pEw->mStatus & 0x4000) {
            pEw = close(pEw);
            continue;
        }
        if (stop_flag == 0 || (pEw->mStatus & 0x2000) ||
            (forced_move_flag && (pEw->mStatus & 0x800)) ||
            (pEw->mAttr & mPass_attr)) {
            pEw->mpMove(pEw);
            if (pEw->mStatus & 0x8000) {
                pEw = close(pEw);
                continue;
            }
            if (pEw->mStatus & 0x200) {
                slow_close_flag = 0;
                for (slow_loop_ctr = mSlow_loop_num; slow_loop_ctr != 0; slow_loop_ctr--) {
                    if (pEw->mStatus & 0x6) {
                        if (pEw->mStatus & 0x4) {
                            pEw->mStatus &= ~0x4;
                        } else if (anm_step(pEw) == 0) {
                            pEw = close(pEw);
                            slow_close_flag = 1;
                            break;
                        }
                    }
                }
                if (slow_close_flag) {
                    continue;
                }
                for (slow_loop_ctr = mSlow_loop_num; slow_loop_ctr != 0; slow_loop_ctr--) {
                    if (pEw->mStatus & 0x18) {
                        if (pEw->mStatus & 0x10) {
                            pEw->mStatus &= ~0x10;
                            Vu0CopyVectorMove(pEw->mOld_pos, pEw->mPos);
                            if (pEw->mStatus & 0x20) {
                                Vu0AddVector(pEw->mSpd, pEw->mSpd, mSpd_add);
                                Vu0AddVector(pEw->mAcc, pEw->mAcc, mAcc_add);
                            }
                            pEw->mAcc[3] = 0.0f;
                            pEw->mSpd[3] = 0.0f;
                        } else {
                            Vu0CopyVectorMove(pEw->mOld_pos, pEw->mPos);
                            Vu0AddVector(pEw->mPos, pEw->mPos, pEw->mSpd);
                            Vu0AddVector(pEw->mSpd, pEw->mSpd, pEw->mAcc);
                        }
                        pEw->mPos[3] = 1.0f;
                    }
                }
            } else {
                if (pEw->mStatus & 0x6) {
                    if (pEw->mStatus & 0x4) {
                        pEw->mStatus &= ~0x4;
                    } else if (anm_step(pEw) == 0) {
                        pEw = close(pEw);
                        continue;
                    }
                }
                if (pEw->mStatus & 0x18) {
                    if (pEw->mStatus & 0x10) {
                        pEw->mStatus &= ~0x10;
                        Vu0CopyVectorMove(pEw->mOld_pos, pEw->mPos);
                        if (pEw->mStatus & 0x20) {
                            Vu0AddVector(pEw->mSpd, pEw->mSpd, mSpd_add);
                            Vu0AddVector(pEw->mAcc, pEw->mAcc, mAcc_add);
                        }
                        pEw->mAcc[3] = 0.0f;
                        pEw->mSpd[3] = 0.0f;
                    } else {
                        Vu0CopyVectorMove(pEw->mOld_pos, pEw->mPos);
                        Vu0AddVector(pEw->mPos, pEw->mPos, pEw->mSpd);
                        Vu0AddVector(pEw->mSpd, pEw->mSpd, pEw->mAcc);
                    }
                    pEw->mPos[3] = 1.0f;
                }
            }
        }
        if ((pEw->mStatus & 1) && !(pEw->mAttr & mEntry_off_attr)) {
            pEw->mDisp_flag &= ~1;
        } else {
            pEw->mDisp_flag |= 1;
        }
        pEw = pEw->mpNext;
    }
    if (stop_flag == 0) {
        mSystem_timer++;
    }
}

#endif

#endif
