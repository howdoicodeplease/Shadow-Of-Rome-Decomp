// Recovered from em02.cpp: Em02_chop_r_arm at 0x256d60, 508 bytes.
// small clean C

#ifndef RECOVERED_EM02_CHOP_R_ARM_CPP
#define RECOVERED_EM02_CHOP_R_ARM_CPP

struct PARTS_INFO {
    unsigned char _pad_0[4];
    unsigned char mJoint;           // +0x4
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[8];
    unsigned char mType;            // +0x8
    unsigned char mSub;             // +0x9
    unsigned char _pad_a[0x26];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0x58];
    float mPos[4];                  // +0x90
    unsigned char _pad_a0[0x40];
    float (*mpBase)[4][4];          // +0xe0
    unsigned char _pad_e4[0x384];
    unsigned short mDam_dir;        // +0x468
    unsigned char _pad_46a[0x27e];
    unsigned int m6e8;              // +0x6e8
    unsigned int m6ec;              // +0x6ec
    void chop_body_set(int no);
    void chop_parts_disp_off(int no);
};

class classSAVEDATA {
public:
    int gain_career(int no, int add);
};

extern PARTS_INFO **DAT_00432c40[];
extern unsigned char DAT_00551400[];
extern unsigned char DAT_00551403;
extern unsigned char DAT_00551410;
extern classSAVEDATA DAT_00551c00;

extern int Dir_base_get(float (*)[4], int);
extern void weapon_blow_set(classEMNPC_CORE *, int, int);
extern void Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern unsigned int Set_blood_neck(classEMNPC_CORE *, float *, unsigned int, unsigned int);
extern unsigned int Set_blood_neck2(classEMNPC_CORE *, float *, unsigned int, unsigned int);
extern unsigned int Set_section_blood(classEMNPC_CORE *, unsigned char, float *, unsigned short);
extern void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

void Em02_chop_r_arm(classEMNPC_CORE *pEm)
{
    float vec[4];
    unsigned int blood;

    if (!DAT_00551400[0x10] && (DAT_00551403 & 2)) {
        return;
    }
    if (!(pEm->m6e8 & 1)) {
        return;
    }
    pEm->mCondition2 |= 0x4000000000;
    if (DAT_00551410) {
        pEm->chop_body_set(1);
    } else {
        pEm->chop_parts_disp_off(18);
        pEm->m6ec = pEm->m6e8;
        pEm->m6e8 &= ~1;
    }
    weapon_blow_set(pEm, 0, Dir_base_get(*pEm->mpBase, pEm->mDam_dir) ^ 1);
    if (!(DAT_00551403 & 1)) {
        Set_all_tbl_efc_pos(35, 1024, pEm->mpBase[DAT_00432c40[pEm->mType][pEm->mSub]->mJoint][3]);
    }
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
    se_call(0x5390600, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
    DAT_00551c00.gain_career(101, 1);
}

#endif
