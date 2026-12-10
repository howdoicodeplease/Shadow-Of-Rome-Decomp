// Recovered from pl10.cpp: pl10_check_stepwalk_hiddenhand at 0x287050, 620 bytes.
// big10 clean C

#ifndef RECOVERED_PL10_CHECK_STEPWALK_HIDDENHAND_CPP
#define RECOVERED_PL10_CHECK_STEPWALK_HIDDENHAND_CPP

// pl10_check_stepwalk_hiddenhand  0x287050  (620 bytes)
// from pl10.cpp.  Action checks while pl10 step-walks with the hidden hand:
// attack (the far-and-facing variant when the target is ahead), search,
// throw, crouch, guard, a step that turns away, then lock-on.

class classPLAYER {
public:
    char pad0[0x14];
    union {
        unsigned int mRno;
        unsigned char mRno0;
    };
    char pad18[0xb2 - 0x18];
    short mRot_y;                   // +0xb2
    char padb4[0x4cc - 0xb4];
    char mType;                     // +0x4cc
    char pad4cd[0x6b0 - 0x4cd];
    float mTarget_dist;             // +0x6b0
    char pad6b4[4];
    float mStick_rad;               // +0x6b8
    short mTarget_dir;              // +0x6bc
    char pad6be[0x7b6 - 0x6be];
    short mStep_dir;                // +0x7b6
};

int Dir_diff_get(int, int);
unsigned int Pl_attack_ck(classPLAYER *, unsigned int);
unsigned int Pl_search_ck(classPLAYER *);
unsigned int Pl_throw_ck(classPLAYER *);
void Pl_lockon_param_set(classPLAYER *, int, int, int);
unsigned int Pl_step_ck(classPLAYER *);
unsigned int Pl_stepwalk_ck(classPLAYER *);
unsigned int Pl_crouch_ck(classPLAYER *);
unsigned int Pl_guard_ck(classPLAYER *);
unsigned int Pl_lockon_ck(classPLAYER *);

#define ABS(x) ((x) < 0 ? -(x) : (x))

unsigned int pl10_check_stepwalk_hiddenhand(classPLAYER *pPl)
{
    if (pPl->mTarget_dist > 9.0f && ABS(Dir_diff_get(pPl->mRot_y, pPl->mTarget_dir)) < 512) {
        if (Pl_attack_ck(pPl, 1))
            return 1;
    } else {
        if (Pl_attack_ck(pPl, 0))
            return 1;
    }
    if (Pl_search_ck(pPl)) {
        pPl->mRno = pPl->mRno0 + 0x2100;
        return 1;
    }
    if (Pl_throw_ck(pPl)) {
        Pl_lockon_param_set(pPl, 43, (unsigned char)(pPl->mType >= 2), 0);
        return 1;
    }
    if (Pl_crouch_ck(pPl)) {
        pPl->mRno = pPl->mRno0 + 0x500;
        return 1;
    }
    if (Pl_guard_ck(pPl)) {
        pPl->mRno = pPl->mRno0 + 0x1b00;
        return 1;
    }
    if (Pl_step_ck(pPl)) {
        short dir = (short)(651.8986f * pPl->mStick_rad) & 0xfff;

        if (ABS(Dir_diff_get(dir, pPl->mStep_dir)) > 512) {
            pPl->mRno = pPl->mRno0 + 0x1900;
            return 1;
        }
    }
    if (Pl_stepwalk_ck(pPl) != 2) {
        if (Pl_lockon_ck(pPl))
            pPl->mRno = pPl->mRno0 + 0x1a00;
        else
            Pl_lockon_param_set(pPl, 0, (unsigned char)(pPl->mType >= 2), 1);
        return 1;
    }
    return 0;
}

#endif
