// Recovered from c_character.cpp: com_damage_life_set at 0x1b8bc0, 300 bytes.
// classCHARACTER::com_damage_life_set; gp table defsym shifted -0x190 (link offset quirk, see TOOLS 'off by 640')

#ifndef RECOVERED_COM_DAMAGE_LIFE_SET_CPP
#define RECOVERED_COM_DAMAGE_LIFE_SET_CPP

// classCHARACTER::com_damage_life_set  0x1b8bc0  (300 bytes)
// Applies damage to a character's life: players go through Pl_life_set,
// other characters take damage scaled by the difficulty rate table and
// clamped to their maximum; one-hit mode kills type 2/8 characters.

extern unsigned char DAT_004be304 __attribute__((section(".data")));
extern unsigned int DAT_004be564 __attribute__((section(".data")));
extern unsigned char DAT_004b1c44[4] __attribute__((section(".sdata")));

class classPLAYER;
void Pl_life_set(classPLAYER *pPl, int dmg, int flag);

class classCHARACTER {
public:
    unsigned char _pad_0;
    unsigned char mChr_type;        // +0x1
    unsigned char _pad_2[0x380 - 2];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x4d3 - 0x384];
    signed char mEm_type;           // +0x4d3
    void com_damage_life_set(int dmg);
};

void classCHARACTER::com_damage_life_set(int dmg)
{
    int life;

    if (mChr_type == 0) {
        if ((DAT_004be564 & 0x100) && dmg > 0)
            Pl_life_set((classPLAYER *)this, -1, -1);
        else
            Pl_life_set((classPLAYER *)this, -dmg, 0);
    } else {
        if (dmg > 0)
            dmg = dmg * DAT_004b1c44[DAT_004be304] / 100;
        life = mLife - dmg;
        if (life > 32767)
            life = 32767;
        if (life < -32767)
            life = -32767;
        mLife = life;
        if (mLife_max < mLife)
            mLife = mLife_max;
        if ((mEm_type == 2 || mEm_type == 8) && (DAT_004be564 & 0x100) && dmg > 0)
            mLife = -1;
    }
}

#endif
