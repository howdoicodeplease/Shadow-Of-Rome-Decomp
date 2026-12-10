// Recovered from pl_common.cpp: Pl_move_damage_high_common at 0x160aa0, 692 bytes.
// player high damage: damage kind by rno1, then damage move

#ifndef RECOVERED_PL_MOVE_DAMAGE_HIGH_COMMON_CPP
#define RECOVERED_PL_MOVE_DAMAGE_HIGH_COMMON_CPP

struct HIT_WORK {
    unsigned char _pad_0[0x6a];
    unsigned short mPower;          // +0x6a
};

class classHIT {
public:
    int mWork_num;
};

class classSAVEDATA;

class classPLAYER {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x28 - 0x18];
    unsigned long mCondition_old;   // +0x28
    unsigned char _pad_30[0x38 - 0x30];
    unsigned long mCondition2;      // +0x38
    unsigned char _pad_40[0xe0 - 0x40];
    float (*mpMat)[4];              // +0xe0
    unsigned char _pad_e4[0x306 - 0xe4];
    short mMomentum;                // +0x306
    unsigned char _pad_308[0x382 - 0x308];
    short mLife;                    // +0x382
    unsigned char _pad_384[0x430 - 0x384];
    classHIT mHit;                  // +0x430
    unsigned char _pad_434[0x448 - 0x434];
    unsigned long mDamage_attr;     // +0x448
    unsigned char _pad_450[0x468 - 0x450];
    unsigned short mDamage_dir;     // +0x468
    unsigned char _pad_46a[0x46e - 0x46a];
    unsigned char mCut_result;      // +0x46e
    unsigned char _pad_46f[0x665 - 0x46f];
    signed char mCom_damage_rno1;   // +0x665
    unsigned char _pad_666[0x66f - 0x666];
    signed char mCom_damage_combo;  // +0x66f
};

extern unsigned int DAT_005233a4;
extern classSAVEDATA DAT_00551c00;

extern "C" void com_damage_init(classPLAYER *, int, int, int, int, signed char);
extern "C" int com_damage_move(classPLAYER *);
extern "C" void Pl_wait_param_set(classPLAYER *, int);
extern "C" void ladder_fall_adjust(classPLAYER *);
extern "C" int Dir_base_get(float (*)[4], int);
extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void gain_career(classSAVEDATA *, int, int);

unsigned int Pl_move_damage_high_common(classPLAYER *pPl)
{
    unsigned int result;
    int time;

    DAT_005233a4 = 2;
    result = 0;
    switch (pPl->mRno2) {
    case 0:
        if (pPl->mCondition_old & 0x20)
            ladder_fall_adjust(pPl);
        switch (pPl->mRno1) {
        case 54:
            if (pPl->mCondition2 & 8) {
                time = 0;
            } else {
                if (pPl->mCom_damage_combo >= 4) {
                    if ((pPl->mMomentum = get_hit_work_adr(&pPl->mHit, 0)->mPower * 2) > 300)
                        pPl->mMomentum = 300;
                    time = 60;
                } else {
                    time = 90;
                }
            }
            com_damage_init(pPl, 2, Dir_base_get(pPl->mpMat, pPl->mDamage_dir) ^ 1, time, -1, 0);
            break;
        case 55:
            com_damage_init(pPl, 3, pPl->mCut_result % 3, 150, -1, 0);
            break;
        case 56:
            com_damage_init(pPl, 4, 0, 120, -1, 0);
            break;
        case 57:
            if (pPl->mCondition2 & 8)
                com_damage_init(pPl, 5, pPl->mCom_damage_rno1, 60, 10, 0);
            else
                com_damage_init(pPl, 5, 1, 120, 10, 0);
            break;
        case 58:
            com_damage_init(pPl, 6, pPl->mCom_damage_rno1, 0, 10, 0);
            if (!(pPl->mDamage_attr & 0xc0))
                gain_career(&DAT_00551c00, 16, 1);
            break;
        }
        pPl->mCom_damage_combo = 0;
        pPl->mRno2++;
    case 1:
        if (com_damage_move(pPl)) {
            if (pPl->mLife >= 0)
                Pl_wait_param_set(pPl, 0);
            else
                *(unsigned int *)&pPl->mRno0 = pPl->mRno0 + 0x02004400;
            result = 1;
        }
        break;
    }
    return result;
}

#endif
