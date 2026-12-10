// Recovered from em03.cpp: Em03_damage_set at 0x34ce10, 580 bytes.
// small clean C

#ifndef RECOVERED_EM03_DAMAGE_SET_CPP
#define RECOVERED_EM03_DAMAGE_SET_CPP

class classEMNPC_EX {
public:
    unsigned char _pad_0[0x30];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x6e8 - 0x38];
    unsigned int m6e8;              // +0x6e8
    unsigned char _pad_6ec[0x75d - 0x6ec];
    signed char mChop_type;         // +0x75d
    signed char mChop_type_keep;    // +0x75e
    void chop_body_set(int no);
    int fracture_set(int no, int flag);
};

extern unsigned char DAT_00551410;

extern unsigned int Set_blood_neck(classEMNPC_EX *, float *, unsigned int, unsigned int);
extern unsigned int Set_blood_neck2(classEMNPC_EX *, float *, unsigned int, unsigned int);
extern unsigned int Set_section_blood(classEMNPC_EX *, unsigned char, float *, unsigned short);
extern int Em03_damage_set_com(classEMNPC_EX *, int);

int Em03_damage_set(classEMNPC_EX *pEm, int dmg_id)
{
    if (dmg_id != 128) {
        switch (pEm->mChop_type) {
        case 1:
            if (pEm->m6e8 & 1) {
                float vec[4];
                unsigned int blood;

                pEm->mCondition2 |= 0x4000000000;
                pEm->chop_body_set(1);
                vec[0] = -22.0f;
                vec[2] = 0.0f;
                vec[1] = 0.0f;
                vec[3] = 1.0f;
                blood = DAT_00551410 ? 380 : 150;
                Set_blood_neck(pEm, vec, blood, 76);
                Set_blood_neck2(pEm, vec, blood, 76);
                vec[0] = -10.0f;
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                Set_section_blood(pEm, 12, vec, 10);
            }
            break;
        case 2:
            if (pEm->m6e8 & 2) {
                float vec[4];
                unsigned int blood;

                pEm->mCondition2 |= 0x4000000000;
                pEm->chop_body_set(2);
                vec[0] = 22.0f;
                vec[2] = 0.0f;
                vec[1] = 0.0f;
                vec[3] = 1.0f;
                blood = DAT_00551410 ? 420 : 180;
                Set_blood_neck(pEm, vec, blood, 80);
                Set_blood_neck2(pEm, vec, blood, 80);
                vec[0] = 10.0f;
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                Set_section_blood(pEm, 16, vec, 10);
            }
            break;
        case 6:
            pEm->mCondition2 |= 0x4000000000;
            pEm->fracture_set(0, 0);
            break;
        case 7:
            pEm->mCondition2 |= 0x4000000000;
            pEm->fracture_set(1, 0);
            break;
        default:
            pEm->mChop_type_keep = -1;
            break;
        }
    }
    return Em03_damage_set_com(pEm, dmg_id);
}

#endif
