// Recovered from pl_common.cpp: Pl_move_search_body at 0x161180, 1992 bytes.
// fable2 clean C

// Recovered from pl_common.cpp: Pl_move_search_body at 0x161180, 1992 bytes.
// The player searches a body on the ground: put the weapons away, turn to the
// body, kneel, then take what the search gives (item, head, cloth), drag the
// body or wake it, and pick the weapons up again.

#ifndef RECOVERED_PL_MOVE_SEARCH_BODY_CPP
#define RECOVERED_PL_MOVE_SEARCH_BODY_CPP

class classPLAYER;

class classMOTION_SPLINE {
public:
    virtual void f0(void);
    virtual unsigned int end_check(unsigned int);
    virtual void set(unsigned int, unsigned int);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x384];
    classPLAYER * mpOwner;                 // +0x384
    unsigned char _pad_388[0x395 - 0x388];
    unsigned char mHand;                   // +0x395
    unsigned char m396;                    // +0x396
};

class classCHARACTER {
public:
    unsigned char _pad_0[0x30];
    unsigned long m30;                     // +0x030
    unsigned char _pad_38[0x90 - 0x38];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0x448 - 0xa0];
    unsigned long mAttribute;              // +0x448
};

class classPLAYER {
public:
    unsigned char _pad_0[0x16];
    unsigned char mRno2;                   // +0x016
    unsigned char mRno3;                   // +0x017
    unsigned char _pad_18[8];
    unsigned long mCondition;              // +0x020
    unsigned long mCondition_old;          // +0x028
    unsigned char _pad_30[0x90 - 0x30];
    float mPos[4];                         // +0x090
    unsigned char _pad_a0[0xb2 - 0xa0];
    short mRot_y;                          // +0x0b2
    unsigned char _pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE * mpMotion_spline;  // +0x21c
    unsigned char _pad_220[0x270 - 0x220];
    short mSearch_type;                    // +0x270
    unsigned char _pad_272[0x448 - 0x272];
    unsigned long mAttribute;              // +0x448
    unsigned char _pad_450[0x514 - 0x450];
    classCHARACTER * mpTarget;             // +0x514
    unsigned char _pad_518[4];
    classWEAPON * mpWeapon[2];             // +0x51c
    unsigned char _pad_524[0x550 - 0x524];
    classWEAPON * mpWeapon_exchange[2];    // +0x550
    unsigned char _pad_558[0x6d0 - 0x558];
    short mCrouch_scr_check_flag;          // +0x6d0
    unsigned char _pad_6d2[0x7ec - 0x6d2];
    unsigned int mPad;                     // +0x7ec
};

extern unsigned int DAT_005233a4;
extern int DAT_004ea16c;
extern unsigned int DAT_00552230;

extern "C" signed char get_search_common_status(void);
extern "C" int com_wep_ex_motion_calc(classPLAYER *, int);
extern "C" void com_wep_ex_motion_set(classPLAYER *, int, int);
extern "C" int Dir_get(float, float, float, float);
extern "C" int Dir_move(short *, int, int);
extern "C" unsigned int frame_no_get(classMOTION_SPLINE *, unsigned int);
extern "C" void status_set(classWEAPON *, int);
extern "C" unsigned int pl_move_search_body_sub00(classPLAYER *);
extern "C" void after_search_drag(void);
extern "C" void set_search_common_status(signed char);
extern "C" void after_search_awaken(void);
extern "C" int Pl_wait_param_set(classPLAYER *, int);

inline int Pl_crouch_ck(classPLAYER * pPl)
{
    if (pPl->mAttribute & 0xc0) {
        if (!(DAT_00552230 & 0x40000)) {
            return 0;
        }
    } else {
        if (!(DAT_00552230 & 0x10000)) {
            return 0;
        }
    }
    if (pPl->mCrouch_scr_check_flag) {
        return pPl->mCrouch_scr_check_flag;
    }
    if (pPl->mPad & 0x800000) {
        return 1;
    }
    return 0;
}

// Drag or wake the body; only the drag keeps the player in its current step.
static inline unsigned int search_body_sub01(classPLAYER * pPl)
{
    switch (pPl->mSearch_type) {
    case 1:
        after_search_drag();
        set_search_common_status(-1);
        return 1;
    case 2:
        after_search_awaken();
        set_search_common_status(-1);
        break;
    }
    return 0;
}

static inline void wep_get(classPLAYER * pPl)
{
    if (pPl->mpWeapon_exchange[0]) {
        pPl->mpWeapon_exchange[0]->mpOwner = pPl;
        pPl->mpWeapon_exchange[0]->mHand = 0;
        pPl->mpWeapon_exchange[0]->m396 = 127;
        status_set(pPl->mpWeapon_exchange[0], 2);
    }
    if (pPl->mpWeapon_exchange[1]) {
        pPl->mpWeapon_exchange[1]->mpOwner = pPl;
        pPl->mpWeapon_exchange[1]->mHand = 1;
        pPl->mpWeapon_exchange[1]->m396 = 127;
        status_set(pPl->mpWeapon_exchange[1], 2);
    }
}

unsigned int Pl_move_search_body(classPLAYER * pPl)
{
    classCHARACTER * pChar;
    classWEAPON * pWep_rh;
    classWEAPON * pWep_lh;
    unsigned int ret_flag;

    pChar = pPl->mpTarget;
    pWep_rh = pPl->mpWeapon[0];
    pWep_lh = pPl->mpWeapon[1];
    DAT_005233a4 = 16;
    ret_flag = 0;
    if (pPl->mRno2 == 0) {
        pPl->mSearch_type = -1;
    } else if (pPl->mSearch_type < 0) {
        pPl->mSearch_type = get_search_common_status();
    }
    switch (pPl->mRno2) {
    case 0: {
        int motion0;
        int frame0;
        if (pWep_rh || pWep_lh) {
            pPl->mpWeapon_exchange[0] = pWep_rh;
            pPl->mpWeapon_exchange[1] = pWep_lh;
            motion0 = 177;
        } else {
            pPl->mpWeapon_exchange[0] = 0;
            pPl->mpWeapon_exchange[1] = 0;
            motion0 = 176;
        }
        frame0 = (pPl->mRno3 = pPl->mCondition_old & 0x80) ? 12 : 0;
        com_wep_ex_motion_set(pPl, com_wep_ex_motion_calc(pPl, 0), 0);
        pPl->mpMotion_spline->set(motion0 | 0xa00 | frame0 << 16, 0x40040);
        pPl->mRno2++;
    }
    case 1:
        if (!Dir_move(&pPl->mRot_y, Dir_get(pPl->mPos[0], pPl->mPos[2], pChar->mPos[0], pChar->mPos[2]), 160)) {
            if (pPl->mpWeapon_exchange[0] || pPl->mpWeapon_exchange[1]) {
                pPl->mRno2++;
            } else {
                pPl->mRno2 += 2;
            }
        }
        if (pPl->mRno3) {
            pPl->mCondition |= 0x80;
        }
        break;
    case 2:
        if (frame_no_get(pPl->mpMotion_spline, 0) > 27) {
            if (pPl->mpWeapon_exchange[0]) {
                status_set(pPl->mpWeapon_exchange[0], 5);
            }
            if (pPl->mpWeapon_exchange[1]) {
                status_set(pPl->mpWeapon_exchange[1], 5);
            }
            pPl->mRno2++;
        }
        if (pPl->mRno3) {
            pPl->mCondition |= 0x80;
        }
        break;
    case 3:
        if (pPl->mpMotion_spline->end_check(0)) {
            pPl->mpMotion_spline->set(((pChar->mAttribute & 7) != 3 ? 178 : 31) | 0xa00, 64);
            DAT_004ea16c |= 0x40;
            pPl->mRno2++;
        }
        pPl->mCondition |= 0x80;
        break;
    case 4:
        if (pPl->mSearch_type >= 0 || (pChar->m30 & 0x800000000UL)) {
            int motion;
            if (Pl_crouch_ck(pPl) && pPl->mRno3) {
                if (pPl->mpWeapon_exchange[0] || pPl->mpWeapon_exchange[1]) {
                    if (!pl_move_search_body_sub00(pPl)) {
                        pPl->mRno2 += 3;
                        motion = 177;
                    } else {
                        motion = -1;
                    }
                } else {
                    if (!pl_move_search_body_sub00(pPl)) {
                        if (!search_body_sub01(pPl)) {
                            pPl->mRno2 += 4;
                            motion = 176;
                        } else {
                            motion = -1;
                        }
                    } else {
                        motion = -1;
                    }
                }
            } else {
                if (pPl->mpWeapon_exchange[0] || pPl->mpWeapon_exchange[1]) {
                    if (!pl_move_search_body_sub00(pPl)) {
                        pPl->mRno2++;
                        motion = 177;
                    } else {
                        motion = -1;
                    }
                } else {
                    if (!pl_move_search_body_sub00(pPl)) {
                        if (!search_body_sub01(pPl)) {
                            pPl->mRno2 += 2;
                            motion = 176;
                        } else {
                            motion = -1;
                        }
                    } else {
                        motion = -1;
                    }
                }
            }
            if (motion >= 0) {
                pPl->mpMotion_spline->set(motion | 0xfff0a00, 0x400c0);
            }
        } else {
            DAT_004ea16c |= 0x40;
        }
        pPl->mCondition |= 0x80;
        break;
    case 5:
    case 7:
        if (frame_no_get(pPl->mpMotion_spline, 0) < 27) {
            wep_get(pPl);
            if (!search_body_sub01(pPl)) {
                pPl->mRno2++;
            }
        }
        pPl->mCondition |= 0x80;
        break;
    case 6:
        if (pPl->mpMotion_spline->end_check(0)) {
            Pl_wait_param_set(pPl, 0);
            ret_flag = 1;
        }
        break;
    case 8:
        if (frame_no_get(pPl->mpMotion_spline, 0) < 25) {
            Pl_wait_param_set(pPl, 0);
            ret_flag = 1;
        }
        if (Pl_crouch_ck(pPl)) {
            pPl->mCondition |= 0x80;
        }
        break;
    }
    pPl->mCondition |= 0x0006000000000001UL;
    return ret_flag;
}

#endif
