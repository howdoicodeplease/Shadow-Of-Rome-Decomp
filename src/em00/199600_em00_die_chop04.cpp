// Recovered from em00.cpp: em00_die_chop04 at 0x199600, 600 bytes.

#ifndef RECOVERED_EM00_DIE_CHOP04_CPP
#define RECOVERED_EM00_DIE_CHOP04_CPP

// Draft for em00_die_chop04 at 0x199600, 600 bytes.

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void frame_add_set(int frame, int blend);
};

struct PARTS_INFO {
    unsigned char _pad_0[10];
    unsigned char mJoint;           // +0xa
};

class classEMNPC_EX {
public:
    unsigned char _pad_0[8];
    unsigned char mType;            // +0x8
    unsigned char mSub;             // +0x9
    unsigned char _pad_a[0xd];
    unsigned char mDie_rno;         // +0x17
    unsigned char _pad_18[0x18];
    unsigned long long mCondition2; // +0x30
    unsigned char _pad_38[0xa8];
    float (*mpBase)[4][4];          // +0xe0
    unsigned char _pad_e4[0x138];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    unsigned char _pad_220[0x248];
    unsigned short mDam_dir;        // +0x468
    unsigned char _pad_46a[0x5e];
    signed char m4c8;               // +0x4c8
    unsigned char _pad_4c9[0x19b];
    signed char mDam_type;          // +0x664
    unsigned char _pad_665[0x83];
    unsigned int m6e8;              // +0x6e8
    unsigned int m6ec;              // +0x6ec
};

extern PARTS_INFO **DAT_00432c40[];
extern unsigned char DAT_00551401;
extern unsigned char DAT_00551403;
extern unsigned char DAT_00551c00[];

extern "C" int Dir_base_get(void *, int);
extern "C" void com_damage_init(void *, int, int, int, int, signed char);
extern "C" int com_damage_move(void *);
extern "C" void chop_parts_disp_off(void *, int);
extern "C" void weapon_flag_reset(void *, int, unsigned long long);
extern "C" void weapon_blow_set(void *, int, int);
extern "C" void Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" unsigned int Set_blood_neck(void *, float *, unsigned int, unsigned int);
extern "C" unsigned int Set_blood_neck2(void *, float *, unsigned int, unsigned int);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);
extern "C" void gain_career(void *, int, int);
extern "C" void func_23e230(classMOTION_SPLINE *, int, int);

int em00_die_chop04(classEMNPC_EX *pEm)
{
    float vec[4];

    if (!pEm->mDie_rno) {
        com_damage_init(pEm, 39, 0, 0, -1, 0);
        if (pEm->m4c8) {
            com_damage_init(pEm, 36, Dir_base_get(pEm->mpBase, pEm->mDam_dir) ^ 1, 0, -1, 0);
        }
        chop_parts_disp_off(pEm, 20);
        pEm->m6ec = pEm->m6e8;
        pEm->m6e8 &= ~4;
        weapon_flag_reset(pEm, 10, 0x4000000000ULL);
        weapon_blow_set(pEm, 10, Dir_base_get(pEm->mpBase, pEm->mDam_dir) ^ 1);
        if (!(DAT_00551403 & 1)) {
            Set_all_tbl_efc_pos(35, 1024, pEm->mpBase[DAT_00432c40[pEm->mType][pEm->mSub]->mJoint][3]);
        }
        vec[0] = 0.0f;
        vec[1] = 0.0f;
        vec[2] = 0.0f;
        vec[3] = 1.0f;
        if (DAT_00551401 == 1) {
            Set_blood_neck(pEm, vec, 240, 457);
        } else {
            Set_blood_neck(pEm, vec, 240, 9);
        }
        Set_blood_neck2(pEm, vec, 240, 9);
        se_call(0x17390600, (unsigned int)pEm, pEm->mpBase[0][3], 0, 0, 0);
        pEm->mCondition2 |= 0x4000000000ULL;
        gain_career(DAT_00551c00, 103, 1);
        pEm->mDie_rno++;
    }
    if (com_damage_move(pEm)) {
        if (pEm->mDam_type == 39) {
            pEm->mpMotion->frame_add_set(0xfff1e74, 0x40000);
        } else {
            func_23e230(pEm->mpMotion, 0, 0);
        }
        return 1;
    }
    return 0;
}

#endif
