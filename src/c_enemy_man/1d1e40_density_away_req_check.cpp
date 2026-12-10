// Recovered from c_enemy_man.cpp: density_away_req_check at 0x1d1e40, 208 bytes.
// nearest free enemy in the density range gets an away request

#ifndef RECOVERED_DENSITY_AWAY_REQ_CHECK_CPP
#define RECOVERED_DENSITY_AWAY_REQ_CHECK_CPP

// Recovered from c_enemy_man.cpp: classENEMY_MAN::density_away_req_check at
// 0x1d1e40, 208 bytes. Picks the nearest free enemy inside the density
// sample range that is not targeting the player, and asks it to move away.

extern "C" float sqrtf(float);

class classOBJ_MODEL;
class classPLAYER;

class classEMNPC_CORE {
public:
    unsigned char mBe_flag;           // +0x000
    unsigned char _pad_1[0x90 - 1];
    float pos[4];                     // +0x090
    unsigned char _pad_a0[0x514 - 0xa0];
    classOBJ_MODEL* mpTarget;         // +0x514
    unsigned char _pad_518[0x7cf - 0x518];
    signed char mAway_req_flag;       // +0x7cf
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST* pNext;   // +0
    classEMNPC_CORE* pEm;   // +4
};

struct EM_DENSITY_WORK {
    float x; // +0
    float z; // +4
};

class classENEMY_MAN {
public:
    unsigned char _pad_0[0x210];
    float mDensity_sample_range; // +0x210
    classEMNPC_CORE* density_away_req_check(EM_DENSITY_WORK* pDens);
};

extern WORK_MAN_LIST* DAT_004e69e8;
extern classPLAYER* DAT_004e6e60;

classEMNPC_CORE* classENEMY_MAN::density_away_req_check(EM_DENSITY_WORK* pDens)
{
    WORK_MAN_LIST* pWork_man_list;
    classEMNPC_CORE* pEm;
    classEMNPC_CORE* pEm_req = 0;
    float dis;
    float near_dis = 3.4028235e38f;
    float x = pDens->x;
    float z = pDens->z;

    for (pWork_man_list = DAT_004e69e8; pWork_man_list; pWork_man_list = pWork_man_list->pNext) {
        pEm = pWork_man_list->pEm;
        if (pEm->mBe_flag & 8) continue;
        if (pEm->mAway_req_flag) continue;
        if (pEm->mpTarget == (classOBJ_MODEL*)DAT_004e6e60) continue;
        dis = sqrtf((x - pEm->pos[0]) * (x - pEm->pos[0])
                  + (z - pEm->pos[2]) * (z - pEm->pos[2]));
        if (dis < mDensity_sample_range) {
            if (near_dis <= dis) continue;
            near_dis = dis;
            pEm_req = pEm;
        }
    }
    if (pEm_req) {
        pEm_req->mAway_req_flag = 1;
    }
    return pEm_req;
}

#endif
