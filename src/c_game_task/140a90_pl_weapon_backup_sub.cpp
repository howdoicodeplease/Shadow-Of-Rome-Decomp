// Recovered from c_game_task.cpp: pl_weapon_backup_sub at 0x140a90, 208 bytes.
// pl_weapon_backup_sub: local declared inside the null-check if

#ifndef RECOVERED_PL_WEAPON_BACKUP_SUB_CPP
#define RECOVERED_PL_WEAPON_BACKUP_SUB_CPP

// classGAME_TASK::pl_weapon_backup_sub (0x140a90): copies the player's
// common data into the save block: for each of the 13 weapon slots the
// weapon id and life (id and life -1 for an empty slot, life refreshed
// when the same weapon is still held), then id, kind, life and vital
// pairs and the four carry/torch/arrow/invincible flags.

class classWEAPON {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    unsigned char _pad_3[0x382 - 3];
    short mLife;                    // +0x382
};

class classPLAYER {
public:
    unsigned char _pad_0[2];
    unsigned char mId;              // +0x02
    unsigned char _pad_3;
    unsigned char mKind;            // +0x04
    unsigned char _pad_5[0x380 - 5];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    short mVital_max;               // +0x384
    unsigned char _pad_386[0x388 - 0x386];
    short mVital;                   // +0x388
    unsigned char _pad_38a[0x4ca - 0x38a];
    signed char mCarry_flag;        // +0x4ca
    signed char mTorch_flag;        // +0x4cb
    signed char mArrow_flag;        // +0x4cc
    signed char mMuteki_flag;       // +0x4cd
    unsigned char _pad_4ce[0x51c - 0x4ce];
    classWEAPON * mpWeapon[13];     // +0x51c
};

class PL_EQIP_WEP {
public:
    short id;
    unsigned short kind;
    unsigned short padding;
    unsigned short life;
};

class PL_CMN_DATA {
public:
    unsigned short id;
    unsigned short kind;
    unsigned short type;
    unsigned char _pad3_2[2];
    unsigned long condition;
    short life;
    short life_max;
    short vital;
    short vital_max;
    signed char carry_flag;
    signed char torch_flag;
    signed char arrow_flag;
    signed char muteki_flag;
    PL_EQIP_WEP equip_wep[13];
    unsigned char _pad4_4[4];
};

class classGAME_TASK {
public:
    void pl_weapon_backup_sub(PL_CMN_DATA * pDst, classPLAYER * pPl);
};

void classGAME_TASK::pl_weapon_backup_sub(PL_CMN_DATA * pDst, classPLAYER * pPl)
{
    int i;

    for (i = 0; i < 13; i++) {
        if (pPl->mpWeapon[i]) {
            classWEAPON * pWep = pPl->mpWeapon[i];
            if (pWep->mId != pDst->equip_wep[i].id) {
                pDst->equip_wep[i].id = pWep->mId;
                pDst->equip_wep[i].life = pPl->mpWeapon[i]->mLife;
            } else if (pWep->mLife != pDst->equip_wep[i].life) {
                pDst->equip_wep[i].life = pWep->mLife;
            }
        } else {
            pDst->equip_wep[i].id = -1;
            pDst->equip_wep[i].life = 0xffff;
        }
    }
    pDst->id = pPl->mId;
    pDst->kind = pPl->mKind;
    pDst->life = pPl->mLife;
    pDst->life_max = pPl->mLife_max;
    pDst->vital = pPl->mVital;
    pDst->vital_max = pPl->mVital_max;
    pDst->carry_flag = pPl->mCarry_flag;
    pDst->torch_flag = pPl->mTorch_flag;
    pDst->arrow_flag = pPl->mArrow_flag;
    pDst->muteki_flag = pPl->mMuteki_flag;
}

#endif
