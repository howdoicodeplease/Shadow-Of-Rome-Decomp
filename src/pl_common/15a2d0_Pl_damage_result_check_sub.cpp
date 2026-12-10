// Recovered from pl_common.cpp: Pl_damage_result_check_sub at 0x15a2d0, 388 bytes.
// Pl_damage_result_check_sub: switch(mode) with case 0 falling into case -1, default goto end (direct jump to epilogue)

#ifndef RECOVERED_PL_DAMAGE_RESULT_CHECK_SUB_CPP
#define RECOVERED_PL_DAMAGE_RESULT_CHECK_SUB_CPP

class classWEAPON {
public:
    unsigned char _pad_0[0x397];
    signed char mType;
    unsigned char _pad_398[0x4e8 - 0x398];
    unsigned long mAttr;
};

class classSAVEDATA {
public:
    void gain_career(int, int);
};

class classCHARACTER {
public:
    unsigned char _pad_0[0xe0];
    float (*mpBase)[4];
    unsigned char _pad_e4[0x448 - 0xe4];
    unsigned long mDamage_attr_old;
    unsigned char _pad_450[0x468 - 0x450];
    unsigned short mDamage_dir;
    unsigned char _pad_46a[0x4ca - 0x46a];
    signed char mCarry_flag;
    unsigned char _pad_4cb;
    signed char m4cc;
    unsigned char _pad_4cd[0x51c - 0x4cd];
    classWEAPON *mpWeapon_rh;
    classWEAPON *mpWeapon_lh;
    unsigned char _pad_524[0x580 - 0x524];
    int m580;
    int m584;
    unsigned char _pad_588[0x5d6 - 0x588];
    signed char m5d6;
    unsigned char _pad_5d7[0x66c - 0x5d7];
    unsigned char m66c;
    unsigned char _pad_66d[0x6cc - 0x66d];
    unsigned int m6cc;
    int weapon_blow_check(void);
    void weapon_blow_auto_set(int);
    void weapon_blow_set(int, int);
};

class classPLAYER : public classCHARACTER {
};

extern classSAVEDATA DAT_00551c00;

int Dir_base_get(float (*)[4], int);

void Pl_damage_result_check_sub(classPLAYER *pPl, int mode)
{
    classWEAPON *pWep_rh;
    classWEAPON *pWep_lh;
    int dmg_dir;
    int blow_count;

    pWep_rh = pPl->mpWeapon_rh;
    pWep_lh = pPl->mpWeapon_lh;
    dmg_dir = Dir_base_get(pPl->mpBase, pPl->mDamage_dir) ^ 1;
    blow_count = 0;
    switch (mode) {
    case 0:
        if (pPl->weapon_blow_check()) {
            pPl->weapon_blow_auto_set(dmg_dir);
            blow_count++;
        }
        if (pWep_rh && pWep_rh->mType == 2 && (pWep_rh->mAttr & 0x800000)) {
            pPl->weapon_blow_set(0, dmg_dir);
            pPl->mCarry_flag = 0;
            blow_count++;
        }
        if (pWep_lh && pWep_lh->mType == 2 && (pWep_lh->mAttr & 0x800000)) {
            pPl->weapon_blow_set(1, dmg_dir);
            blow_count++;
        }
        if (!(pPl->mDamage_attr_old & 0xc0))
            DAT_00551c00.gain_career(27, blow_count);
    case -1:
        break;
    default:
        goto end;
    }
    if (pPl->m580) {
        pPl->m580 = 0;
        pPl->m584 = 0;
    }
    if (pPl->m4cc > 1) {
        pPl->m4cc = 1;
        pPl->m5d6++;
    }
    pPl->m6cc = 0;
    pPl->m66c = 0;
end:
    ;
}

#endif
