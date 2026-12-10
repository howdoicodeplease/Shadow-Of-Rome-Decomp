// Recovered from pl_common.cpp: Pl_wait_param_set at 0x159da0, 1112 bytes.
// Pl_step/crouch/throw inlines, unsigned lockon_flag, decl order lockon/throw/crouch/type, (x<<24)+0x2800+rno0 sum order

// Pl_wait_param_set at 0x159da0, 1112 bytes.

#ifndef RECOVERED_PL_WAIT_PARAM_SET_CPP
#define RECOVERED_PL_WAIT_PARAM_SET_CPP

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mAttr;            // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x20 - 0x18];
    unsigned long mCondition;       // +0x20
    unsigned long mCondition_old;   // +0x28
    unsigned char _pad_30[0x448 - 0x30];
    unsigned long mAttribute;       // +0x448
    unsigned char _pad_450[0x4cc - 0x450];
    signed char mArrow_flag;        // +0x4cc
    unsigned char _pad_4cd[0x51c - 0x4cd];
    classWEAPON * mpWeapon[13];     // +0x51c
    unsigned char _pad_550[0x690 - 0x550];
    unsigned int mRno_next;         // +0x690
    unsigned char _pad_694[0x6d0 - 0x694];
    short mCrouch_scr_check_flag;   // +0x6d0
    unsigned char _pad_6d2[0x7ec - 0x6d2];
    unsigned int mPad;              // +0x7ec
};

extern unsigned int DAT_00552230;

extern "C" int Pl_equip_back_status_get(classPLAYER *);

#define RNO(p) (*(unsigned int *)&(p)->mRno0)

inline int Pl_step_ck(classPLAYER * pPl)
{
    if (!(pPl->mAttribute & 0xc0)) {
        if (pPl->mCondition & 0x20000000000UL) {
            return 1;
        }
        return 0;
    } else {
        if (pPl->mCondition & 0x400000000000UL) {
            return 1;
        }
        return 0;
    }
}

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

inline int crouch_turn_check(classPLAYER * pPl)
{
    classWEAPON * pCarry = pPl->mpWeapon[1];
    if (pPl->mPad & 0x10000) {
        if (!(pPl->mAttribute & 0xc0)) {
            return 1;
        }
        if (!(pPl->mPad & 0x400000) || (pCarry && (pCarry->mAttr & 0x800000000000UL))) {
            return 1;
        }
        return 2;
    }
    return 0;
}

inline int throw_type_get(classPLAYER * pPl, int type)
{
    classWEAPON * pWep = pPl->mpWeapon[2];
    switch (type) {
    case 1:
        if (pWep && (pWep->mAttr & 2)) {
            return 3;
        }
        if (pPl->mArrow_flag > 1) {
            return 4;
        }
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    }
    return 0;
}

inline unsigned char Pl_arrow_ck(classPLAYER * pPl)
{
    return !(pPl->mArrow_flag < 2);
}

int Pl_wait_param_set(classPLAYER * pPl, int rno)
{
    unsigned int lockon_flag;
    int throw_flag;
    int crouch_flag;
    int type;

    if (Pl_step_ck(pPl)) {
        RNO(pPl) = pPl->mRno0 + 0x600;
        return 1;
    }
    lockon_flag = crouch_turn_check(pPl);
    throw_flag = pPl->mCondition & 0x8000000;
    if (rno >= 0) {
        crouch_flag = (pPl->mCondition | pPl->mCondition_old) & 0x80;
    } else {
        crouch_flag = Pl_crouch_ck(pPl);
    }
    type = Pl_equip_back_status_get(pPl);
    switch (type) {
    case 0:
        if (crouch_flag) {
            RNO(pPl) = pPl->mRno0 + 0x200;
            break;
        }
        if (throw_flag) {
            return 0;
        }
        if (lockon_flag) {
            if (pPl->mRno1 == 29) {
                if (Pl_arrow_ck(pPl) == 0) {
                    RNO(pPl) = pPl->mRno0 + 0x1d00;
                } else {
                    RNO(pPl) = pPl->mRno0 + 0x4002800;
                    pPl->mRno_next = pPl->mRno0 + 0x1d00;
                }
                return 1;
            }
            if (pPl->mRno1 != 25) {
                if (Pl_arrow_ck(pPl) == 0) {
                    RNO(pPl) = pPl->mRno0 + 0x1900;
                } else {
                    RNO(pPl) = pPl->mRno0 + 0x4002700;
                    pPl->mRno_next = pPl->mRno0 + 0x1900;
                }
                return 1;
            }
        } else {
            if (pPl->mRno1) {
                if (Pl_arrow_ck(pPl) == 0) {
                    RNO(pPl) = pPl->mRno0;
                } else {
                    RNO(pPl) = pPl->mRno0 + 0x4002800;
                    pPl->mRno_next = pPl->mRno0;
                }
                return 1;
            }
        }
        break;
    case 1:
    case 2:
    case 3:
        RNO(pPl) = (throw_type_get(pPl, type) << 24) + 0x2800 + pPl->mRno0;
        if (rno <= 0) {
            if (crouch_flag) {
                pPl->mRno_next = pPl->mRno0 + 0x200;
            } else if (lockon_flag) {
                pPl->mRno_next = pPl->mRno0 + 0x1900;
            } else {
                pPl->mRno_next = pPl->mRno0;
            }
        } else {
            pPl->mRno_next = (rno << 8) + pPl->mRno0;
        }
        return 1;
    }
    return 0;
}

#endif
