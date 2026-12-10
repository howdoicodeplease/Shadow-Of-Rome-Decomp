// Recovered from pl00.cpp: Pl00_attack_ck at 0x16cda0, 1392 bytes.
// fable2 clean C

// Recovered from pl00.cpp: Pl00_attack_ck at 0x16cda0, 1392 bytes.
// Attack command check of the main player. `type` picks which commands are
// open in the current state (0 standing, 1-3 inside a combo, 4 run attack,
// 5 lock-on throw, 6 step, 7 damage counter, 8 hold, 9 cancel window).
// Returns the command result, -1 while a combo input is still pending.

#ifndef RECOVERED_PL00_ATTACK_CK_CPP
#define RECOVERED_PL00_ATTACK_CK_CPP

class classWEAPON {
public:
    unsigned char _pad_0[0x4e8];
    unsigned long mWep_attr;               // +0x4e8
};

class classPLAYER {
public:
    unsigned char _pad_0[0x4cc];
    signed char mArrow_flag;               // +0x4cc
    unsigned char _pad_4cd[0x51c - 0x4cd];
    classWEAPON *mpWeapon[3];              // +0x51c
    unsigned char _pad_528[0x64c - 0x528];
    signed char mCom_attack_combo_count;   // +0x64c
    unsigned char _pad_64d[0x66c - 0x64d];
    signed char mCom_damage_signal;        // +0x66c
    unsigned char _pad_66d[0x6c8 - 0x66d];
    unsigned char mAttack_change_timer;    // +0x6c8
    unsigned char _pad_6c9[3];
    unsigned int mAttack_ctrl_flag;        // +0x6cc
    unsigned char _pad_6d0[0x7f4 - 0x6d0];
    unsigned int mPad_trg;                 // +0x7f4
};

extern "C" unsigned int Pl_attack_ck_cmd_hold(classPLAYER *);
extern "C" unsigned int Pl_attack_ck_cmd_drop(classPLAYER *);
extern "C" unsigned int Pl_attack_ck_cmd_sitatuki(classPLAYER *);
extern "C" unsigned int Pl_attack_ck_cmd_reserve(classPLAYER *);
extern "C" unsigned int Pl_attack_ck_cmd_appeal(classPLAYER *, int);
extern "C" unsigned int Pl_attack_ck_cmd_normal(classPLAYER *, int);
extern "C" unsigned int Pl_attack_ck_cmd_tuki(classPLAYER *);
extern "C" unsigned int Pl_attack_ck_cmd_kick(classPLAYER *);
extern "C" void Pl_attack_param_set(classPLAYER *, unsigned int, unsigned int);
extern "C" unsigned int Pl_attack_ck_cmd_rolling(classPLAYER *);
extern "C" unsigned int Pl_attack_ck_cmd_german(classPLAYER *);

unsigned int Pl00_attack_ck(classPLAYER *pPl, unsigned int type)
{
    classWEAPON *pWep_rh;
    classWEAPON *pWep_lh;
    classWEAPON *pWep_rb;
    int flag;

    pWep_rh = pPl->mpWeapon[0];
    pWep_lh = pPl->mpWeapon[1];
    pWep_rb = pPl->mpWeapon[2];
    switch (type) {
    case 0:
        if ((flag = Pl_attack_ck_cmd_hold(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_drop(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_sitatuki(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_reserve(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_appeal(pPl, 0)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_normal(pPl, 0)) != 0) return flag;
        break;
    case 1:
        if ((flag = Pl_attack_ck_cmd_hold(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_drop(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_sitatuki(pPl)) != 0) return flag;
        if (pPl->mAttack_ctrl_flag & 0xc) return -1;
        if ((flag = Pl_attack_ck_cmd_appeal(pPl, 0)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_normal(pPl, 0)) != 0) return flag;
        break;
    case 2:
        if ((flag = Pl_attack_ck_cmd_hold(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_drop(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_sitatuki(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_tuki(pPl)) != 0) return flag;
        if (pPl->mAttack_ctrl_flag & 0xc) return -1;
        if ((flag = Pl_attack_ck_cmd_appeal(pPl, 0)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_normal(pPl, 0)) != 0) return flag;
        break;
    case 3:
        if ((flag = Pl_attack_ck_cmd_hold(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_drop(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_sitatuki(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_kick(pPl)) != 0) return flag;
        if (pPl->mAttack_ctrl_flag & 0xc) return -1;
        if ((flag = Pl_attack_ck_cmd_appeal(pPl, 0)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_normal(pPl, 0)) != 0) return flag;
        break;
    case 4:
        if ((flag = Pl_attack_ck_cmd_normal(pPl, 1)) != 0) return flag;
        break;
    case 5:
        if (pPl->mAttack_ctrl_flag & 0xc) return 1;
        if ((pPl->mPad_trg & 0x20000) && (!pWep_rb || (pWep_rb->mWep_attr & 0x1000000))) {
            Pl_attack_param_set(pPl, 0, 4);
            return 1;
        }
        if ((pPl->mPad_trg & 0x40000) && pPl->mArrow_flag == 3
            && (!pWep_lh || (pWep_lh->mWep_attr & 0x1000000))) {
            Pl_attack_param_set(pPl, 1, 2);
            return 2;
        }
        break;
    case 6:
        if (pPl->mAttack_change_timer) {
            if ((flag = Pl_attack_ck_cmd_appeal(pPl, 1)) != 0) return flag;
        } else {
            if ((flag = Pl_attack_ck_cmd_rolling(pPl)) != 0) return flag;
        }
        break;
    case 7:
        if (pPl->mCom_damage_signal == 2) {
            Pl_attack_param_set(pPl, 5, 17);
            return 1;
        }
        break;
    case 8:
        if ((flag = Pl_attack_ck_cmd_german(pPl)) != 0) return flag;
        break;
    case 9:
        if (pPl->mAttack_ctrl_flag & 0x400) {
            flag = 0;
        } else {
            flag = pPl->mAttack_ctrl_flag & 0x30;
        }
        if (pPl->mCom_attack_combo_count < 0) {
            if ((pPl->mPad_trg & 0x20000) && flag == 16) return 0;
            if ((pPl->mPad_trg & 0x40000) && flag == 32) return 0;
            if ((pPl->mPad_trg & 0x80000) && pWep_rh && flag == 16) return 0;
        }
        if ((flag = Pl_attack_ck_cmd_hold(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_tuki(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_kick(pPl)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_appeal(pPl, 0)) != 0) return flag;
        if ((flag = Pl_attack_ck_cmd_normal(pPl, 0)) != 0) return flag;
        break;
    }
    return 0;
}

#endif
