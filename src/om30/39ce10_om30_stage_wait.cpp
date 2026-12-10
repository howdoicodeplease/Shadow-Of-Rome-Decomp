// Recovered from om30.cpp: om30_stage_wait at 0x39ce10, 944 bytes.
// group2: om30_stage_wait

// Recovered from om30.cpp: om30_stage_wait at 0x39ce10, 944 bytes.
// The breakable stage of object 30 waiting for hits: a hit takes the damage
// off its life, makes it briefly invincible, plays the hit effect at the hit
// position and the attacker's hit sound. When the life runs out it sets its
// stage flag, switches to the broken model part, starts exploding, throws a
// debris piece from the top joint (aimed away from the attacker when there
// is one) and plays the break sound and effect; otherwise the hit sound.

#ifndef RECOVERED_OM30_STAGE_WAIT_CPP
#define RECOVERED_OM30_STAGE_WAIT_CPP

#define OM_POS(p) ((float *)((char *)(p) + 0x90))

#include "include/vu0.h"

class classHIT;
class classWEAPON;

struct HIT_WORK {
    unsigned char _pad_0[0x90];
    sceVu0FVECTOR mHit_pos;         // +0x90
};

struct _JNT_WK {
    unsigned char _pad_0[0x30];
    sceVu0FVECTOR mTrans;           // +0x30
    unsigned char _pad_40[0xc0 - 0x40];
    float mRot[3];                  // +0xc0
    unsigned char _pad_cc[0xe0 - 0xcc];
};

class classMODEL {
public:
    unsigned int mFlag;             // +0x0
    unsigned char _pad_4[0x40 - 4];
    sceVu0FVECTOR mPos;             // +0x40
    unsigned char _pad_50[0x80 - 0x50];
    _JNT_WK *mpJnt;                 // +0x80
    void parts_disp_change(int no, int ctrl);
};

class classOBJ_MODEL {
public:
    unsigned char mFlag;            // +0x0
    unsigned char mType;            // +0x1
    unsigned char mId;              // +0x2
    unsigned char _pad_3[0x90 - 3];
    sceVu0FVECTOR mPos;             // +0x90
    unsigned char _pad_a0[0x384 - 0xa0];
    classOBJ_MODEL *mpOwner;        // +0x384
};

class classOM_PART {
public:
    unsigned char _pad_0[0x18];
    unsigned char mRno;             // +0x18
    unsigned char _pad_19[0x3c0 - 0x19];
    sceVu0FVECTOR mPos;             // +0x3c0
    short mAng_x;                   // +0x3d0
    short mAng_y;                   // +0x3d2
    short mAng_z;                   // +0x3d4
};

class classWORK_MAN {
public:
    classOM_PART *malloc(unsigned int type, unsigned int id, unsigned int a3, unsigned int a4);
};

class classOM {
public:
    unsigned char _pad_0[0x14];
    unsigned char mRno0;            // +0x14
    unsigned char mRno1;            // +0x15
    unsigned char mRno2;            // +0x16
    unsigned char mRno3;            // +0x17
    unsigned char _pad_18[0x30 - 0x18];
    unsigned long mCondition;       // +0x30
    unsigned char _pad_38[0x50 - 0x38];
    classMODEL mModel;              // +0x50
    unsigned char _pad_d4[0x382 - 0x50 - sizeof(classMODEL)];
    short mHp;                      // +0x382
    unsigned char _pad_384[0x430 - 0x384];
    char mHit[0xc];                 // +0x430 (classHIT)
    unsigned char _pad_43c[0x474 - 0x43c];
    classOBJ_MODEL *mpDamage_obj;   // +0x474
    unsigned char _pad_478[0x4cd - 0x478];
    signed char mMuteki;            // +0x4cd
    unsigned char _pad_4ce[0x6b0 - 0x4ce];
    unsigned short mFlag_no;        // +0x6b0
    int damage_check(unsigned int id, unsigned int flag);
};

extern unsigned int DAT_00552264[];
extern classWORK_MAN DAT_004e69e0;

extern "C" HIT_WORK *get_hit_work_adr(classHIT *, int);
extern "C" void Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);
extern "C" void se_call_setid_com(unsigned int, classOBJ_MODEL *, unsigned char, unsigned char, float *, unsigned int, signed char, unsigned char);
extern "C" void se_call(unsigned int, classOM *, float *, unsigned int, signed char, unsigned char);
extern "C" short Dir_get(float, float, float, float);
extern "C" int throw_param_set(classWEAPON *, int, classOBJ_MODEL *);

static inline void event_flag_set(unsigned int no)
{
    DAT_00552264[no >> 5] |= 1 << (no & 31);
}

void om30_stage_wait(classOM *pOm)
{
    sceVu0FVECTOR pos;
    classMODEL *pMod;
    classOM_PART *pWep;
    _JNT_WK *pJnt;
    int damage;
    classOBJ_MODEL *pObj;

    pMod = &pOm->mModel;
    if (!(damage = pOm->damage_check(0, 1))) {
        return;
    }
    pOm->mHp -= (short)damage;
    pOm->mMuteki = 10;
    sceVu0CopyVector(pos, get_hit_work_adr((classHIT *)pOm->mHit, 0)->mHit_pos);
    *(float *)0x700002e0 = 1.0f / pos[3];
    pos[0] *= *(float *)0x700002e0;
    pos[1] *= *(float *)0x700002e0;
    pos[2] *= *(float *)0x700002e0;
    pos[3] = 1.0f;
    Set_all_tbl_efc_pos(45, 0x100800, pos);
    pObj = pOm->mpDamage_obj;
    switch (pObj->mType) {
    case 4:
        if (pObj->mpOwner) {
            switch (pObj->mpOwner->mType) {
            default:
            case 0:
                se_call_setid_com(0x16000600, pObj, pObj->mType, pObj->mId, pObj->mPos, 0, 0, 0);
                break;
            case 2:
                se_call_setid_com(0x34000600, pObj, pObj->mType, pObj->mId, pObj->mPos, 0, 0, 0);
                break;
            }
        }
        break;
    }
    pOm->mCondition |= 1;
    if (pOm->mHp <= 0) {
        pOm->mHp = -1;
        if (pOm->mFlag_no) {
            event_flag_set(pOm->mFlag_no);
        }
        pMod->parts_disp_change(1, 21);
        pOm->mRno0 = 1;
        pOm->mRno1 = 1;
        pOm->mRno2 = 2;
        pOm->mRno3 = 0;
        pMod->mFlag &= ~0x40000;
        pMod->mFlag |= 0x800;
        pOm->mCondition |= 0x2000000000;
        if ((pWep = DAT_004e69e0.malloc(4, 42, 0, 0)) != 0) {
            pJnt = &pMod->mpJnt[1];
            sceVu0CopyVector(pWep->mPos, pJnt->mTrans);
            pWep->mPos[1] += 200.0f;
            pWep->mAng_x = 1024.0f + pJnt->mRot[0];
            pWep->mAng_z = pJnt->mRot[2];
            if (pOm->mpDamage_obj) {
                pWep->mAng_y = Dir_get(OM_POS(pOm)[0], OM_POS(pOm)[2], pOm->mpDamage_obj->mPos[0], pOm->mpDamage_obj->mPos[2]);
            } else {
                pWep->mAng_y = pJnt->mRot[1];
            }
            pWep->mRno = 6;
            throw_param_set((classWEAPON *)pWep, 5, 0);
        }
        se_call(0x172a0600, pOm, OM_POS(pOm), 0, 0, 0);
        pos[0] = pMod->mPos[0];
        pos[1] = 275.0f + pMod->mPos[1];
        pos[2] = pMod->mPos[2];
        *(int *)&pos[3] = 0x3f800000;
        Set_all_tbl_efc_pos(42, 0x100800, pos);
    } else {
        se_call(0x142a0600, pOm, OM_POS(pOm), 0, 0, 0);
    }
}

#endif
