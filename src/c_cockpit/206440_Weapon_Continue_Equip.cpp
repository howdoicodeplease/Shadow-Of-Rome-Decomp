// Recovered from c_cockpit.cpp: Weapon_Continue_Equip at 0x206440, 176 bytes.
// Weapon_Continue_Equip matched (group2)

#ifndef RECOVERED_WEAPON_CONTINUE_EQUIP_CPP
#define RECOVERED_WEAPON_CONTINUE_EQUIP_CPP

// classITEM_DISP::Weapon_Continue_Equip at 0x206440 (c_cockpit.cpp).

class classCHARACTER {
public:
    unsigned char _pad_0[0x51c];
    int mWeapon[4];            // +0x51c
};

class classITEM_DISP {
public:
    int mIcon[4];              // +0x0
    short mTimer[4];           // +0x10
    int * mpWeapon[4];         // +0x18
    unsigned char m28;
    unsigned char m29;         // +0x29
    void Weapon_Continue_Equip(unsigned int item_id, unsigned int r_index);
};

extern classCHARACTER * DAT_004e6e60;
extern unsigned long DAT_00434570[];
extern unsigned char DAT_00436170[];

void classITEM_DISP::Weapon_Continue_Equip(unsigned int item_id, unsigned int r_index)
{
    classCHARACTER * pChr;
    unsigned int id;
    unsigned int idx;
    unsigned long type;

    id = item_id & 0xff;
    pChr = DAT_004e6e60;
    type = DAT_00434570[id] & 3;
    switch (type) {
    case 0:
        return;
    case 1:
    case 2:
    case 3:
        break;
    }
    idx = r_index & 0xf;
    mIcon[idx] = DAT_00436170[id];
    mTimer[idx] = 0;
    mpWeapon[idx] = &pChr->mWeapon[r_index];
    if (r_index == 0 && type == 3) {
        m29 = 128;
    }
}

#endif
