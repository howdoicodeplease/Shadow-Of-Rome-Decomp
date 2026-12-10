#ifndef RECOVERED_EMC_ENV_SIGHT_PRESEARCH_CPP
#define RECOVERED_EMC_ENV_SIGHT_PRESEARCH_CPP

// Recovered from emc_env_func.cpp: Emc_env_sight_presearch at 0x290e40,
// 244 bytes.  State 1 runs classLOCKON_MAN::target_sight_presearch on the
// 0x4e7080 instance with the presearch list at controller+0x710, limit 32,
// the +0x640 model, the +0xe0 + 0x432c40-table(+0xa << 6) + 0x30 position,
// radius +0x64c, sight angles +0x656/+0x654, the +0x648 object's +0x71 part
// id and neck_dir_calc(model, -1) on the stack.  State 0/default return 0.

class classOBJ_MODEL;
class classLOCKON_MAN;
class classEMNPC_CORE;
struct LOCKON_PRESEARCH_WORK {
    char pad[0x40];
};

struct OBJ_SUB {
    char pad0[0xa];
    unsigned char m0a;
};

struct EM_DATA {
    char pad0[0x71];
    signed char m71;
};

class classOBJ_MODEL {
public:
    char pad0[0x8];
    unsigned char m8;
    unsigned char m9;
    char pad1[0xe0 - 0xa];
    unsigned int mE0;
};

class classEMNPC_CORE {
public:
    int neck_dir_calc(int neck_no);
};

class classEM_CONTROLLER {
public:
    char pad0[0x63c];
    signed char m63c;
    char pad1[0x640 - 0x63d];
    classOBJ_MODEL *mpObj;
    char pad2[0x648 - 0x644];
    EM_DATA *mpEm;
    float m64c;
    char pad4[0x654 - 0x650];
    short m654;
    short m656;
    char pad5[0x710 - 0x658];
    LOCKON_PRESEARCH_WORK m710;
};

class classLOCKON_MAN {
public:
    int target_sight_presearch(LOCKON_PRESEARCH_WORK *pList, int limit,
                               classOBJ_MODEL *pObj, float *null_pos,
                               float sight_rad, short sight_ang,
                               short sight_ang_x, int parts_id,
                               int sight_dir);
};

extern classLOCKON_MAN DAT_004e7080;
extern OBJ_SUB **DAT_00432c40[1];

int Emc_env_sight_presearch(classEM_CONTROLLER *pCtrl)
{
    classOBJ_MODEL *pObj;
    EM_DATA *pEm;
    int parts_id;
    int sight_dir;
    unsigned int idx;

    switch (pCtrl->m63c) {
    case 0:
        break;
    case 1:
        pEm = pCtrl->mpEm;
        pObj = pCtrl->mpObj;
        parts_id = 0;
        if (pEm != 0)
            parts_id = pEm->m71;
        idx = DAT_00432c40[pObj->m8][pObj->m9]->m0a;
        sight_dir = ((classEMNPC_CORE *)pObj)->neck_dir_calc(-1);
        return DAT_004e7080.target_sight_presearch(
            &pCtrl->m710, 32, pObj,
            (float *)(pObj->mE0 + (idx << 6) + 0x30), pCtrl->m64c,
            pCtrl->m656, pCtrl->m654, parts_id, sight_dir);
    }
    return 0;
}

#endif
