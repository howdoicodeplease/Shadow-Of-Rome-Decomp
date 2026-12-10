// Recovered from c_emnpc_core.cpp: init_param_hit_init at 0x24ed10, 348 bytes.
// init_param_hit_init

#ifndef RECOVERED_INIT_PARAM_HIT_INIT_CPP
#define RECOVERED_INIT_PARAM_HIT_INIT_CPP

// classEMNPC_CORE::init_param_hit_init at 0x24ed10 (348 bytes).

struct HIT_WORK;
class classOBJ_MODEL;

struct EM_HIT_SIZE_TBL {
    unsigned char hit_id;          // +0x0
    unsigned char _pad_1;
    signed char jnt0;              // +0x2
    signed char jnt1;              // +0x3
    float (*pOfs0)[4];             // +0x4
    float (*pOfs1)[4];             // +0x8
    float rad0;                    // +0xc
    float rad1;                    // +0x10
    short hit_num;                 // +0x14
    short time_div;                // +0x16
};

struct EM_HIT_INIT_TBL {
    int num;                       // +0x0
    EM_HIT_SIZE_TBL * pSize;       // +0x4
};

struct JNT_WORK {
    float mat[4][4];
};

class classHIT {
public:
    HIT_WORK * init(classOBJ_MODEL * pModel, int num);
    HIT_WORK * hit_work_set(int id, int group, int hit_id,
                            float (*pPos0)[4], float (*pPos1)[4],
                            float rad0, float rad1, int hit_num,
                            float time_div);
    HIT_WORK * hit_work_set(int id, int group, int hit_id,
                            float (*pMat)[4][4], float (*pOfs0)[4],
                            float (*pOfs1)[4], float rad0, float rad1,
                            int hit_num, float time_div);
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x60];
    float mMat[4][4];              // +0x60
    unsigned char _pad_a0[0xe0 - 0xa0];
    JNT_WORK * mpJnt;              // +0xe0
    unsigned char _pad_e4[0x430 - 0xe4];
    classHIT mHit;                 // +0x430
    int init_param_hit_init(EM_HIT_INIT_TBL * pHit_tbl);
};

int classEMNPC_CORE::init_param_hit_init(EM_HIT_INIT_TBL * pHit_tbl)
{
    EM_HIT_SIZE_TBL * pHit_size;
    float (*pPos0)[4];
    float (*pPos1)[4];
    float (*pMat)[4][4];
    int i;
    int rep;

    rep = 0;
    if (pHit_tbl != 0) {
    mHit.init((classOBJ_MODEL *)this, pHit_tbl->num);
    pHit_size = pHit_tbl->pSize;
    for (i = 0; i < pHit_tbl->num; i++, pHit_size++) {
        if (pHit_size->pOfs0 == 0) {
            if (pHit_size->jnt0 < 0) {
                pPos0 = (float (*)[4])mMat[3];
            } else {
                pPos0 = (float (*)[4])mpJnt[pHit_size->jnt0].mat[3];
            }
            if (pHit_size->jnt1 < 0) {
                pPos1 = (float (*)[4])mMat[3];
            } else {
                pPos1 = (float (*)[4])mpJnt[pHit_size->jnt1].mat[3];
            }
            mHit.hit_work_set(i, pHit_size->hit_id, (int)this, pPos0, pPos1,
                              pHit_size->rad0, pHit_size->rad1, pHit_size->hit_num, pHit_size->time_div);
        } else {
            if (pHit_size->jnt0 < 0) {
                pMat = (float (*)[4][4])mMat;
            } else {
                pMat = (float (*)[4][4])mpJnt[pHit_size->jnt0].mat;
            }
            mHit.hit_work_set(i, pHit_size->hit_id, (int)this, pMat, pHit_size->pOfs0, pHit_size->pOfs1,
                              pHit_size->rad0, pHit_size->rad1, pHit_size->hit_num, pHit_size->time_div);
        }
    }
    rep = 1;
    }
    return rep;
}

#endif
