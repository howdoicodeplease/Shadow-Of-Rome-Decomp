// Recovered from em35.cpp: em35_damage_set at 0x362140, 468 bytes.
// inner switch on m48d, temp for m75a

// em35_damage_set at 0x362140, 468 bytes.

#ifndef RECOVERED_EM35_DAMAGE_SET_CPP
#define RECOVERED_EM35_DAMAGE_SET_CPP

class classOBJ_MODEL {
public:
    unsigned char _pad_0[4];
};

class classCHARACTER : public classOBJ_MODEL {
public:
    int aux_control_start(classOBJ_MODEL *, void *, unsigned int, unsigned int);
};

class classPLAYER : public classCHARACTER {
};

class classEMNPC_EX : public classCHARACTER {
public:
    unsigned char _pad_4[0xe0 - 4];
    float (*mpWmat)[4];             // +0xe0
    unsigned char _pad_e4[0x458 - 0xe4];
    unsigned long m458;             // +0x458
    unsigned char _pad_460[0x468 - 0x460];
    unsigned short mDamage_dir;     // +0x468
    unsigned char _pad_46a[0x484 - 0x46a];
    classPLAYER *mpHold;            // +0x484
    unsigned char _pad_488[4];
    signed char m48c;               // +0x48c
    signed char m48d;               // +0x48d
    unsigned char _pad_48e[0x665 - 0x48e];
    signed char m665;               // +0x665
    unsigned char _pad_666[0x71e - 0x666];
    unsigned char m71e;             // +0x71e
    unsigned char _pad_71f[0x738 - 0x71f];
    int m738;                       // +0x738
    unsigned char _pad_73c[0x75a - 0x73c];
    short m75a;                     // +0x75a
    unsigned char _pad_75c[2];
    signed char m75e;               // +0x75e
    unsigned char _pad_75f[0x780 - 0x75f];
    signed char m780;               // +0x780
};

void Human_damage_set_prepare(classEMNPC_EX *);
void Human_fake_attack_check(classEMNPC_EX *);
void Human_guard_reaction_setup(classEMNPC_EX *);
int Em03_damage_set_com(classEMNPC_EX *, int);
int Dir_base_get(float (*)[4], int);
extern "C" void Human_com_damage_set(classEMNPC_EX *, int, int, int, int, int);
extern "C" void FUN_001da130(void);

int em35_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    classPLAYER *pPl;

    pEm->m75e = -1;
    pEm->m75a = 2;
    switch (dmg_id) {
    case 2:
        pEm->m71e = 3;
        Human_fake_attack_check(pEm);
        {
            int t = pEm->m75a;
            int dir = Dir_base_get(pEm->mpWmat, pEm->mDamage_dir) ^ 1;
            Human_com_damage_set(pEm, 59, dir, t, 10, 0);
        }
        pEm->m738 = 0;
        break;
    case 8:
        Human_guard_reaction_setup(pEm);
        if ((pEm->m780 & 0xf0) == 0x20)
            pEm->m780 = (pEm->m780 & 0xf) | 0x10;
        if (pEm->m458 & 0x178)
            pEm->m780 = (pEm->m780 & 0xf0) | 1;
        if ((pEm->m780 & 0xf) == 0) {
            Human_com_damage_set(pEm, 16, pEm->m780, 0, 0, 0);
            pEm->m738 = 0;
        } else {
            Human_com_damage_set(pEm, 16, pEm->m780, 0, 10, 0);
            pEm->m738 = 0;
        }
        break;
    case 13:
        pPl = pEm->mpHold;
        switch (pEm->m48d) {
        case 5:
            if (pPl->aux_control_start(pEm, (void *)FUN_001da130, 5, -1) < 0) {
                pEm->m48c = 0;
                return 0;
            }
            Human_com_damage_set(pEm, 23, pEm->m665, 0, 0, 0);
            pEm->m738 = 0;
            pEm->m71e = 3;
            break;
        default:
            pEm->m48c = 0;
            return 0;
        }
        break;
    default:
        return Em03_damage_set_com(pEm, dmg_id);
    }
    Human_damage_set_prepare(pEm);
    return 1;
}

#endif
