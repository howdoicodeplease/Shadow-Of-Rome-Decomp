// Recovered from c_player.cpp: player_weapon_init at 0x14a9e0, 1600 bytes.
// fable2 clean C

// Recovered from player.cpp: classPLAYER::player_weapon_init at 0x14a9e0, 1600 bytes.
// Clears the weapon slots, then either re-equips the weapons carried over
// in the game work (continue) or gives the character its starting set.

#ifndef RECOVERED_PLAYER_WEAPON_INIT_CPP
#define RECOVERED_PLAYER_WEAPON_INIT_CPP

class classCHARACTER;
class classITEM_DISP;
class classWEAPON;

struct KEEP_WEAPON {
    short id;                      // +0x0
    unsigned short type;           // +0x2
    short _pad_4;
    unsigned short life;           // +0x6
};

struct GAME_WORK {
    unsigned char _pad_0[0xe8];
    unsigned short mArea_no;       // +0xe8
    unsigned char _pad_ea[0xfc - 0xea];
    unsigned char mFlag;           // +0xfc
    unsigned char _pad_fd[0x154 - 0xfd];
    KEEP_WEAPON mWeapon[13];       // +0x154
};

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;             // +0x2
    unsigned char _pad_3[9];
    unsigned char mc;              // +0xc
    unsigned char _pad_d[0x390 - 0xd];
    float m390[4];                 // +0x390
    unsigned char _pad_3a0[0x51c - 0x3a0];
    classWEAPON *mpWeapon[13];     // +0x51c
    void player_weapon_init(void);
};

extern GAME_WORK DAT_004be200;
extern classITEM_DISP DAT_004ff610;

extern "C" classWEAPON *weapon_equip(classPLAYER *, int, int, int, int, void *, int);
extern "C" void Weapon_Continue_Equip(classITEM_DISP *, unsigned int, unsigned int);

void classPLAYER::player_weapon_init(void)
{
    unsigned int d0;

    for (d0 = 0; d0 < 13; d0++) {
        mpWeapon[d0] = 0;
    }
    if (!(DAT_004be200.mFlag & 1)) {
        for (d0 = 0; d0 < 13; d0++) {
            if (DAT_004be200.mWeapon[d0].id >= 0) {
                weapon_equip(this, DAT_004be200.mWeapon[d0].id, 0, DAT_004be200.mWeapon[d0].type,
                             d0, &m390, DAT_004be200.mWeapon[d0].life);
            }
        }
        if (DAT_004be200.mWeapon[0].id < 0) {
            Weapon_Continue_Equip(&DAT_004ff610, DAT_004be200.mWeapon[2].id, 0);
        } else {
            Weapon_Continue_Equip(&DAT_004ff610, DAT_004be200.mWeapon[0].id, 0);
        }
        if (DAT_004be200.mWeapon[1].id < 0) {
            Weapon_Continue_Equip(&DAT_004ff610, DAT_004be200.mWeapon[3].id, 1);
        } else {
            Weapon_Continue_Equip(&DAT_004ff610, DAT_004be200.mWeapon[1].id, 1);
        }
    } else {
        switch (mId) {
        case 4:
        case 5:
            if (mId == 4) {
                weapon_equip(this, 112, 0, 0, 6, &m390, -1);
                weapon_equip(this, 116, 0, 0, 10, &m390, -1);
            } else {
                weapon_equip(this, 113, 0, 0, 6, &m390, -1);
                weapon_equip(this, 114, 0, 0, 7, &m390, -1);
                weapon_equip(this, 117, 0, 0, 10, &m390, -1);
            }
        case 0:
            switch (DAT_004be200.mArea_no == 1 ? mc + 1 : 0) {
            case 0:
                break;
            case 1:
                weapon_equip(this, 54, 0, 0, 10, &m390, -1);
                weapon_equip(this, 50, 0, 0, 6, &m390, -1);
                break;
            case 2:
                weapon_equip(this, 55, 0, 0, 10, &m390, -1);
                weapon_equip(this, 52, 0, 0, 6, &m390, -1);
                break;
            case 3:
                weapon_equip(this, 66, 0, 0, 10, &m390, -1);
                break;
            case 4:
                weapon_equip(this, 67, 0, 0, 10, &m390, -1);
                break;
            }
            break;
        case 1:
        case 6:
            break;
        case 3:
        case 10:
            if (weapon_equip(this, 19, 0, 0, 0, &m390, -1)) {
                Weapon_Continue_Equip(&DAT_004ff610, 19, 0);
            }
            break;
        case 16:
            weapon_equip(this, 193, 0, 0, 12, &m390, -1);
            break;
        case 17:
            weapon_equip(this, 193, 0, 0, 12, &m390, -1);
            break;
        case 18:
            weapon_equip(this, 193, 0, 0, 12, &m390, -1);
            weapon_equip(this, 195, 0, 0, 10, &m390, -1);
            break;
        case 19:
            weapon_equip(this, 193, 0, 0, 12, &m390, -1);
            weapon_equip(this, 196, 0, 0, 10, &m390, -1);
            break;
        case 20:
            weapon_equip(this, 193, 0, 0, 12, &m390, -1);
            weapon_equip(this, 197, 0, 0, 10, &m390, -1);
            break;
        case 21:
            weapon_equip(this, 193, 0, 0, 12, &m390, -1);
            weapon_equip(this, 207, 0, 0, 10, &m390, -1);
            break;
        case 22:
            weapon_equip(this, 119, 0, 0, 12, &m390, -1);
            break;
        case 23:
            break;
        case 32:
            weapon_equip(this, 186, 0, 0, 11, &m390, -1);
            weapon_equip(this, 191, 0, 0, 8, &m390, -1);
            weapon_equip(this, 192, 0, 0, 9, &m390, -1);
            weapon_equip(this, 185, 0, 0, 10, &m390, -1);
            break;
        }
    }
}

#endif
