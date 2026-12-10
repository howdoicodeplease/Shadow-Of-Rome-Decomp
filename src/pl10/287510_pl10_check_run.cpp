// Recovered from pl10.cpp: pl10_check_run at 0x287510, 400 bytes.
// pl10_check_run: check chain, run mode compare in || chain

#ifndef RECOVERED_PL10_CHECK_RUN_CPP
#define RECOVERED_PL10_CHECK_RUN_CPP

// pl10_check_run (0x287510): per-frame action checks while the pl10
// player runs. Search, attack, hide shift, throw, step walk, lock-on, turn
// and quick turn each switch the routine and return 1; running on in the
// same run mode returns 0, anything else drops back to the base routine.

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char _pad_15[0x17 - 0x15];
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x4cc - 0x18];
    signed char mRno_stack;         // +0x4cc
};

unsigned int Pl_search_ck(classPLAYER *);
unsigned int Pl_attack_ck(classPLAYER *, unsigned int);
unsigned int Pl_hide_shift_ck(classPLAYER *, unsigned int);
unsigned int Pl_throw_ck(classPLAYER *);
void Pl_lockon_param_set(classPLAYER *, int, int, int);
unsigned int Pl_stepwalk_ck(classPLAYER *);
unsigned int Pl_lockon_ck(classPLAYER *);
unsigned int Pl_turn_ck(classPLAYER *);
unsigned int Pl_quickturn_ck(classPLAYER *);
unsigned int Pl_run_ck(classPLAYER *);

#define RNO_SET(p, v) (*(unsigned int *)&(p)->mRno0 = (v) + (p)->mRno0)

inline unsigned char pl_rno_stack_ck(classPLAYER * pPl)
{
    int ret = pPl->mRno_stack >= 2;
    return ret;
}

unsigned int pl10_check_run(classPLAYER * pPl)
{
    unsigned int flag;

    if (Pl_search_ck(pPl)) {
        RNO_SET(pPl, 0x2100);
        return 1;
    }
    if (Pl_attack_ck(pPl, 1)) {
        return 1;
    }
    if ((flag = Pl_hide_shift_ck(pPl, 0)) != 0) {
        if (flag == 1) {
            RNO_SET(pPl, 0xf00);
        } else {
            RNO_SET(pPl, 0x1000c00);
        }
        return 1;
    }
    if (Pl_throw_ck(pPl)) {
        Pl_lockon_param_set(pPl, 43, pl_rno_stack_ck(pPl), 0);
        return 1;
    }
    if ((flag = Pl_stepwalk_ck(pPl)) != 0) {
        if (flag == 1) {
            RNO_SET(pPl, 0x1d00);
        } else {
            RNO_SET(pPl, 0x1e00);
        }
        return 1;
    }
    if (Pl_lockon_ck(pPl) || Pl_turn_ck(pPl) || Pl_quickturn_ck(pPl)
        || !(flag = Pl_run_ck(pPl)) || flag != pPl->mRno3 + 1) {
        RNO_SET(pPl, 0);
        return 1;
    }
    return 0;
}

#endif
