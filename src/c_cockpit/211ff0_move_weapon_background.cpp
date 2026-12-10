// Recovered from c_cockpit.cpp: move_weapon_background at 0x211ff0, 944 bytes.
// move_weapon_background

#ifndef RECOVERED_MOVE_WEAPON_BACKGROUND_CPP
#define RECOVERED_MOVE_WEAPON_BACKGROUND_CPP

// classGAUGE::move_weapon_background at 0x211ff0 (c_cockpit.cpp).

class classWORK_MAN;

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mKind;           // +0x2
    unsigned char _pad_3[0x380 - 3];
    short mLife_max;               // +0x380
    short mLife;                   // +0x382
};

class classPLAYER {
public:
    unsigned char _pad_0[0x51c];
    classWEAPON * mpWeapon[2];     // +0x51c
};

class classGAUGE {
public:
    unsigned char _pad_0[0x78];
    unsigned char mWeapon_set_pos[2]; // +0x78
    void move_weapon_background(void);
};

struct WEAPON_ATTR {
    unsigned long long attr;
};

extern classWORK_MAN DAT_004e69e0;
extern unsigned int DAT_004ff648[];
extern WEAPON_ATTR DAT_00434570[];
// static unsigned char wep_life_cnt[2];
extern unsigned char DAT_004b1c34 __attribute__((section(".sdata")));
extern unsigned char DAT_004b1c35 __attribute__((section(".sdata")));

extern "C" classPLAYER * get_pl_work_adr(classWORK_MAN *, int, void *);

#define LIFE_RATE(w) (((w)->mLife * 100) / (w)->mLife_max)
#define WARN_RGB(c) (((c) << 27) | ((c) * 262 + 0x10103f))
#define NORMAL_RGB 0x20606060

void classGAUGE::move_weapon_background(void)
{
    classPLAYER * pPl;
    unsigned char hand_id_r;
    unsigned char hand_id_l;

    pPl = get_pl_work_adr(&DAT_004e69e0, 0, 0);
    if (!pPl) {
        return;
    }
    hand_id_r = mWeapon_set_pos[0];
    if (pPl->mpWeapon[hand_id_r]) {
        if (LIFE_RATE(pPl->mpWeapon[hand_id_r]) < 20) {
            DAT_004b1c35++;
            DAT_004b1c35 &= 0x1f;
            DAT_004ff648[hand_id_r] = WARN_RGB(DAT_004b1c35);
        } else {
            DAT_004b1c35 = 0;
            DAT_004ff648[hand_id_r] = NORMAL_RGB;
        }
        hand_id_l = mWeapon_set_pos[1];
        if ((DAT_00434570[pPl->mpWeapon[hand_id_r]->mKind].attr & 3) == 3) {
            DAT_004b1c34 = DAT_004b1c35;
            if (LIFE_RATE(pPl->mpWeapon[hand_id_r]) < 20) {
                DAT_004ff648[hand_id_l] = WARN_RGB(DAT_004b1c34);
            } else {
                DAT_004ff648[hand_id_l] = NORMAL_RGB;
            }
        } else if (pPl->mpWeapon[hand_id_l]) {
            if (LIFE_RATE(pPl->mpWeapon[hand_id_l]) < 20) {
                DAT_004b1c34++;
                DAT_004b1c34 &= 0x1f;
                DAT_004ff648[hand_id_l] = WARN_RGB(DAT_004b1c34);
            } else {
                DAT_004b1c34 = 0;
                DAT_004ff648[hand_id_l] = NORMAL_RGB;
            }
        } else {
            DAT_004b1c34 = 0;
            DAT_004ff648[hand_id_l] = NORMAL_RGB;
        }
    } else {
        hand_id_l = mWeapon_set_pos[1];
        DAT_004b1c35 = 0;
        DAT_004ff648[hand_id_r] = NORMAL_RGB;
        if (pPl->mpWeapon[hand_id_l]) {
            if (LIFE_RATE(pPl->mpWeapon[hand_id_l]) < 20) {
                DAT_004b1c34++;
                DAT_004b1c34 &= 0x1f;
                DAT_004ff648[hand_id_l] = WARN_RGB(DAT_004b1c34);
            } else {
                DAT_004b1c34 = 0;
                DAT_004ff648[hand_id_l] = NORMAL_RGB;
            }
        } else {
            DAT_004b1c34 = 0;
            DAT_004ff648[hand_id_l] = NORMAL_RGB;
        }
    }
}

#endif
