// Recovered from em31.cpp: em31_special_weapon_receive at 0x3a54a0, 964 bytes.
// em31 catches the partner's thrown weapon; pWep left uninitialised when list_search fails, as in retail

// em31_special_weapon_receive at 0x3a54a0, 868 bytes.
// em31 walks the route to the hand-over point, waits there for the
// partner's thrown weapon and catches it when it lands close by, then
// gives up after a while or once the catch motion ends.

#ifndef RECOVERED_EM31_SPECIAL_WEAPON_RECEIVE_CPP
#define RECOVERED_EM31_SPECIAL_WEAPON_RECEIVE_CPP

struct EMPLOT_EMR_NODE_WORK {
    unsigned short mType;
    char pad0[0x20 - 2];
    float mPos[4];                  // +0x20
};

class classENEMY_PLOT;
class classEMNPC_CORE;

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(int no);
    virtual void mot_set(unsigned int mot, unsigned int attr);
};

class classWEAPON {
public:
    char pad0[0x90];
    float mPos[4];                  // +0x90
    char pad1[0x384 - 0xa0];
    classEMNPC_CORE *mpOwner;       // +0x384
    char pad2[0x395 - 0x388];
    unsigned char m395;             // +0x395
    signed char m396;               // +0x396
    signed char mStatus;            // +0x397
    char pad3[0x4e8 - 0x398];
    unsigned long mAttr;            // +0x4e8
};

struct WORK_MAN_LIST {
    WORK_MAN_LIST *mpNext;
    classWEAPON *mpWork;            // +0x4
};

class classWORK_MAN {
public:
    WORK_MAN_LIST *list_search(unsigned char, unsigned char, unsigned char, WORK_MAN_LIST *);
};

class classEMNPC_CORE {
public:
    char pad0[2];
    unsigned char mId;
    char pad1[0x90 - 3];
    float mPos[4];                  // +0x90
    char pad3[0xb2 - 0xa0];
    short mRot_y;                   // +0xb2
    char pad4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad5[0x73b - 0x220];
    unsigned char mRno3;            // +0x73b
};

struct EM31_WORK {
    char pad0[4];
    short mTimer;                   // +4
    char pad1[2];
    unsigned char m8;
    char pad2[0x28 - 9];
    EMPLOT_EMR_NODE_WORK *mpNode;   // +0x28
    char pad4[0x4e - 0x2c];
    unsigned char m4e;
    unsigned char m4f;
};

extern EM31_WORK *DAT_004b1f4c __attribute__((section(".sdata")));
extern classENEMY_PLOT DAT_00556a10;
extern classWORK_MAN DAT_004e69e0;

extern "C" {
EMPLOT_EMR_NODE_WORK *emr_next_node_get(classENEMY_PLOT *, EMPLOT_EMR_NODE_WORK *);
EMPLOT_EMR_NODE_WORK *emr_node_get(classENEMY_PLOT *, int, int);
void com_wep_ex_motion_set(classEMNPC_CORE *, int, int);
float Vu0_distance(float *, float *);
short Dir_get(float, float, float, float);
void Dir_move(short *, short, short);
void status_set(classWEAPON *, int);
}

void em31_special_weapon_receive(classEMNPC_CORE *pEm)
{
    classWEAPON *pWep;
    WORK_MAN_LIST *pList;
    float dist;
    short dir;
    float yy;

    switch (pEm->mRno3) {
    case 0:
        pEm->mRno3++;
        DAT_004b1f4c->m8 = 1;
        DAT_004b1f4c->mpNode = emr_node_get(&DAT_00556a10, 3, 2);
        com_wep_ex_motion_set(pEm, 0, 0);
        pEm->mpMotion->mot_set(2562, 64);
        break;
    case 1:
        if (Vu0_distance(pEm->mPos, DAT_004b1f4c->mpNode->mPos) < 100.0f) {
            if (DAT_004b1f4c->mpNode->mType == 2) {
                pEm->mRno3++;
                DAT_004b1f4c->mTimer = 120;
                DAT_004b1f4c->mpNode = emr_node_get(&DAT_00556a10, 3, 3);
                com_wep_ex_motion_set(pEm, 1, 0);
                pEm->mpMotion->mot_set(2608, 64);
            } else if ((DAT_004b1f4c->mpNode = emr_next_node_get(&DAT_00556a10, DAT_004b1f4c->mpNode)) == 0) {
                pEm->mRno3++;
                com_wep_ex_motion_set(pEm, 1, 0);
                pEm->mpMotion->mot_set(2608, 64);
                return;
            }
        }
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], DAT_004b1f4c->mpNode->mPos[0],
                      DAT_004b1f4c->mpNode->mPos[2]);
        Dir_move(&pEm->mRot_y, dir, 128);
        break;
    case 2:
        pList = DAT_004e69e0.list_search(4, pEm->mId == 49 ? 208 : 209, 0, 0);
        if (pList)
            pWep = pList->mpWork;
        if (pWep) {
            dist = Vu0_distance(pEm->mPos, pWep->mPos);
            if (pWep->mStatus == 6 && dist < 330.0f) {
                yy = pWep->mPos[1] - pEm->mPos[1];
                if (yy > 0.0f && yy < 300.0f) {
                    pEm->mRno3++;
                    com_wep_ex_motion_set(pEm, 0, 0);
                    pEm->mpMotion->mot_set(2614, 64);
                    status_set(pWep, 2);
                    pWep->mpOwner = pEm;
                    pWep->m396 = -1;
                    switch (pWep->mAttr & 3) {
                    case 1:
                    case 3:
                        pWep->m395 = 0;
                        break;
                    case 2:
                        pWep->m395 = 1;
                        break;
                    }
                }
            }
        }
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], DAT_004b1f4c->mpNode->mPos[0],
                      DAT_004b1f4c->mpNode->mPos[2]);
        Dir_move(&pEm->mRot_y, dir, 128);
        if (DAT_004b1f4c->mTimer) {
            DAT_004b1f4c->mTimer--;
        } else {
            DAT_004b1f4c->m8 = 0;
            DAT_004b1f4c->m4f = 0;
            DAT_004b1f4c->m4e = 0;
        }
        break;
    case 3:
        if (pEm->mpMotion->end_check(0)) {
            DAT_004b1f4c->m8 = 0;
            DAT_004b1f4c->m4f = 0;
            DAT_004b1f4c->m4e = 0;
        }
        break;
    }
}

#endif
