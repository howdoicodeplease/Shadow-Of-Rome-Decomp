// Recovered from c_em_controller.cpp: coded_func07 at 0x232490, 276 bytes.
// big10 clean C

// Recovered from c_em_controller.cpp: coded_func07 at 0x232490.
// Picks the character target by team: for a group-2 controller the choice
// flips. arg0 0 picks the colosseum team leader, 1 the player (or the other
// way round for group 2). Locks the controller onto it; returns 0 when no
// such character exists.

#ifndef RECOVERED_CODED_FUNC07_CPP
#define RECOVERED_CODED_FUNC07_CPP

class classWORK_CORE;
class classCHARACTER;

class classEM_CONTROLLER {
public:
    unsigned char _pad_0[0x640];
    classWORK_CORE *mpCtrl_env_class;       // +0x640
    unsigned char _pad_644[0x659 - 0x644];
    unsigned char m659;                     // +0x659
    unsigned char _pad_65a[0x680 - 0x65a];
    short m680;                             // +0x680
    short m682;                             // +0x682
    unsigned char _pad_684[0x69c - 0x684];
    classCHARACTER *mpCharacter_target;     // +0x69c
    unsigned char _pad_6a0[0x704 - 0x6a0];
    unsigned short m704;                    // +0x704
    unsigned char _pad_706[2];
    unsigned short m708;                    // +0x708
};

class classCOLOSSEUM {
public:
    classCHARACTER *team_battle_reader_get(int);
};

extern classCOLOSSEUM DAT_0055f830;
extern classCHARACTER *DAT_004e6e60;
int Emc_env_char_group_get(classWORK_CORE *);

int coded_func07(classEM_CONTROLLER *pCtrl, int arg0, int, int, int)
{
    classCHARACTER *pChar;
    int type;

    type = 0;
    pChar = 0;
    switch (Emc_env_char_group_get(pCtrl->mpCtrl_env_class)) {
    case 1:
        type = 0;
        break;
    case 2:
        type = 1;
        break;
    }
    type ^= arg0;
    switch (type) {
    case 0:
        pChar = DAT_0055f830.team_battle_reader_get(1);
        break;
    case 1:
        pChar = DAT_004e6e60;
        break;
    }
    if (pChar != 0) {
        pCtrl->m704 |= 1;
        pCtrl->m708 |= 1;
        pCtrl->mpCharacter_target = pChar;
        if (pCtrl->m708 & 1) {
            pCtrl->m682 = pCtrl->m680;
            pCtrl->m659 = 1;
        }
        return 1;
    }
    return 0;
}

#endif
