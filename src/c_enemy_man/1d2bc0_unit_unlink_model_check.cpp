// Recovered from c_enemy_man.cpp: unit_unlink_model_check at 0x1d2bc0, 240 bytes.
// unit_unlink_model_check matched (group2)

#ifndef RECOVERED_UNIT_UNLINK_MODEL_CHECK_CPP
#define RECOVERED_UNIT_UNLINK_MODEL_CHECK_CPP

// classENEMY_MAN::unit_unlink_model_check at 0x1d2bc0 (c_enemy_man.cpp).

class classEMNPC_UNIT {
public:
    unsigned char _pad_0[6];
    unsigned short mAttr;          // +0x6
    unsigned char _pad_8[0x44 - 8];
    unsigned int mArea;            // +0x44
    unsigned char _pad_48[0x6cc - 0x48];
    signed char mModel_link;       // +0x6cc
};

struct UNIT_LIST {
    UNIT_LIST * pNext;             // +0x0
    classEMNPC_UNIT * pUnit;       // +0x4
};

class classENEMY_MAN {
public:
    void unit_unlink_model_check(int flag);
};

extern UNIT_LIST * DAT_00526aa8;
extern UNIT_LIST * DAT_00526aa4;
extern unsigned short DAT_004be2ee;

extern "C" void unit_unlink_model(classENEMY_MAN *, classEMNPC_UNIT *);

static inline void unlink_list(classENEMY_MAN * pMan, UNIT_LIST * pList, int flag)
{
    classEMNPC_UNIT * pUnit;

    while (pList) {
        pUnit = pList->pUnit;
        pList = pList->pNext;
        if ((pUnit->mArea != DAT_004be2ee || flag) && pUnit->mModel_link && (pUnit->mAttr & 4)) {
            unit_unlink_model(pMan, pUnit);
        }
    }
}

void classENEMY_MAN::unit_unlink_model_check(int flag)
{
    unlink_list(this, DAT_00526aa8, flag);
    unlink_list(this, DAT_00526aa4, flag);
}

#endif
