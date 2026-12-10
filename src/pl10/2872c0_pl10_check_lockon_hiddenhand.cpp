// Recovered from pl10.cpp: pl10_check_lockon_hiddenhand at 0x2872c0, 488 bytes.
// pl10_check_lockon_hiddenhand: !(x>1) slti at; flag!=2 branch first

#ifndef RECOVERED_PL10_CHECK_LOCKON_HIDDENHAND_CPP
#define RECOVERED_PL10_CHECK_LOCKON_HIDDENHAND_CPP

class classPLAYER {
public:
    char pad0[0x14];
    union {
        unsigned int mRno;
        unsigned char mRno0;
    };
    char pad18[0x4cc - 0x18];
    char mType;
};

unsigned int Pl_attack_ck(classPLAYER *, unsigned int);
unsigned int Pl_search_ck(classPLAYER *);
unsigned int Pl_throw_ck(classPLAYER *);
void Pl_lockon_param_set(classPLAYER *, int, int, int);
unsigned int Pl_step_ck(classPLAYER *);
unsigned int Pl_stepwalk_ck(classPLAYER *);
unsigned int Pl_crouch_ck(classPLAYER *);
unsigned int Pl_guard_ck(classPLAYER *);
unsigned int Pl_lockon_ck(classPLAYER *);

unsigned int pl10_check_lockon_hiddenhand(classPLAYER *pPl)
{
    int flag;

    if (Pl_attack_ck(pPl, 0))
        return 1;
    if (Pl_search_ck(pPl)) {
        pPl->mRno = pPl->mRno0 + 0x2100;
        return 1;
    }
    if (!(pPl->mType > 1) || pPl->mType == 3) {
        if (Pl_throw_ck(pPl)) {
            if (pPl->mType == 3)
                pPl->mRno = pPl->mRno0 + 0x2b00;
            else
                Pl_lockon_param_set(pPl, 43, (unsigned char)(pPl->mType >= 2), 0);
            return 1;
        }
        if (Pl_step_ck(pPl)) {
            pPl->mRno = pPl->mRno0 + 0x1c00;
            return 1;
        }
        if ((flag = Pl_stepwalk_ck(pPl)) != 0) {
            if (flag == 1)
                pPl->mRno = pPl->mRno0 + 0x1d00;
            else
                pPl->mRno = pPl->mRno0 + 0x1e00;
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
    }
    flag = Pl_lockon_ck(pPl);
    if (flag != 2) {
        if (flag)
            pPl->mRno = pPl->mRno0 + 0x1900;
        else
            Pl_lockon_param_set(pPl, 0, (unsigned char)(pPl->mType >= 2), 1);
        flag = 1;
    } else {
        flag = 0;
    }
    return flag;
}

#endif
