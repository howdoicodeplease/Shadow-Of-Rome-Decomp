// Recovered from emf6.cpp: emf6_special_weapon_supply at 0x3add60, 944 bytes.
// clean C; supply table is a 4-byte struct copied from .sdata 0x4b1828 (lwc1/swc1)

// emf6_special_weapon_supply at 0x3add60 (emf6.cpp)
// emf6 fetches a new weapon: it walks the route to the supply point, waits
// there, takes the next weapon of the supply table (keeping its old one as
// the spare) and walks back along the route until it reaches the arena.

#ifndef RECOVERED_EMF6_SPECIAL_WEAPON_SUPPLY_CPP
#define RECOVERED_EMF6_SPECIAL_WEAPON_SUPPLY_CPP

struct EMPLOT_EMR_NODE_WORK {
    unsigned short mType;           // +0x0
    unsigned char _pad_2[0x20 - 2];
    float mPos[4];                  // +0x20
};

class classENEMY_PLOT {
public:
    EMPLOT_EMR_NODE_WORK *emr_near_node_get(float *, int);
    EMPLOT_EMR_NODE_WORK *emr_next_node_get(EMPLOT_EMR_NODE_WORK *);
    EMPLOT_EMR_NODE_WORK *emr_prev_node_get(EMPLOT_EMR_NODE_WORK *, int);
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int v1(int no);
    virtual void set(unsigned int no, unsigned int attr);
};

class classWEAPON {
public:
    unsigned char _pad_0[0x395];
    unsigned char m395;             // +0x395
    void motion_id_set(int);
};

struct EMF6_FREE {
    unsigned char _pad_0[4];
    short m4;                       // +0x4
    unsigned char _pad_6[2];
    unsigned char m8;               // +0x8
    unsigned char _pad_9[2];
    unsigned char mB;               // +0xb
    unsigned char _pad_c[0x24 - 0xc];
    EMPLOT_EMR_NODE_WORK *mpNode;   // +0x24
    unsigned char mSupply_no;       // +0x28
};

struct SUPPLY_TBL {
    unsigned char id[4];
};

class classEMNPC_CORE {
public:
    char pad0[0x90];
    float mPos[4];                  // +0x90
    char pad_a0[0xb2 - 0xa0];
    short mDir_y;                   // +0xb2
    char pad_b4[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion;   // +0x21c
    char pad1[0x4cd - 0x220];
    signed char m4cd;               // +0x4cd
    char pad_4ce[0x51c - 0x4ce];
    classWEAPON *mpWeapon[3];       // +0x51c
    char pad3[0x730 - 0x528];
    signed char m730;               // +0x730
    char pad4[0x73b - 0x731];
    unsigned char mEmnpc_rno3;      // +0x73b

    void com_wep_ex_motion_set(int, int);
    classWEAPON *weapon_equip(int, int, int, int, float (*)[4], int);
};

extern EMF6_FREE *DAT_004b1f58 __attribute__((section(".sdata")));
extern SUPPLY_TBL DAT_004b1828 __attribute__((section(".sdata")));
extern classENEMY_PLOT DAT_00556a10;

float Vu0_distance(float *, float *);
short Dir_get(float, float, float, float);
int Dir_move(short *, short, short);

void emf6_special_weapon_supply(classEMNPC_CORE *pEm)
{
    float dist;
    short dir;
    SUPPLY_TBL supply_weapon_id_tbl = DAT_004b1828;

    switch (pEm->mEmnpc_rno3) {
    case 0:
        pEm->mEmnpc_rno3++;
        DAT_004b1f58->m8 = 1;
        DAT_004b1f58->mpNode = DAT_00556a10.emr_near_node_get(pEm->mPos, 3);
        pEm->com_wep_ex_motion_set(0, 0);
        pEm->mpMotion->set(2562, 64);
        break;
    case 1:
        dist = Vu0_distance(pEm->mPos, DAT_004b1f58->mpNode->mPos);
        if (dist < 150.0f) {
            if (DAT_004b1f58->mpNode && DAT_004b1f58->mpNode->mType == 2) {
                pEm->m4cd = -1;
            }
            if (!(DAT_004b1f58->mpNode = DAT_00556a10.emr_next_node_get(DAT_004b1f58->mpNode))) {
                pEm->mEmnpc_rno3++;
                DAT_004b1f58->m4 = 300;
                pEm->com_wep_ex_motion_set(0, 0);
                pEm->mpMotion->set(2608, 64);
                break;
            }
        }
        if (pEm->m4cd) {
            pEm->m730 |= 2;
        }
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], DAT_004b1f58->mpNode->mPos[0], DAT_004b1f58->mpNode->mPos[2]);
        Dir_move(&pEm->mDir_y, dir, 128);
        break;
    case 2:
        if (DAT_004b1f58->m4) {
            DAT_004b1f58->m4--;
            break;
        }
        pEm->mEmnpc_rno3++;
        if (pEm->mpWeapon[0]) {
            pEm->mpWeapon[2] = pEm->mpWeapon[0];
            pEm->mpWeapon[2]->motion_id_set(-1);
            pEm->mpWeapon[2]->m395 = 2;
            pEm->mpWeapon[0] = 0;
        } else {
            pEm->mpWeapon[2] = pEm->weapon_equip(184, 0, 0, 2, 0, -1);
        }
        pEm->mpWeapon[0] = pEm->weapon_equip(supply_weapon_id_tbl.id[DAT_004b1f58->mSupply_no], 0, 0, 0, 0, -1);
        DAT_004b1f58->mSupply_no = (DAT_004b1f58->mSupply_no + 1) & 3;
        pEm->com_wep_ex_motion_set(0, 0);
        pEm->mpMotion->set(2562, 64);
        DAT_004b1f58->mpNode = DAT_00556a10.emr_near_node_get(pEm->mPos, 3);
        DAT_004b1f58->mpNode = DAT_00556a10.emr_prev_node_get(DAT_004b1f58->mpNode, 3);
        break;
    case 3:
        pEm->m730 |= 2;
        dist = Vu0_distance(pEm->mPos, DAT_004b1f58->mpNode->mPos);
        if (dist < 150.0f) {
            if (DAT_004b1f58->mpNode->mType == 2) {
                DAT_004b1f58->m8 = 0;
                DAT_004b1f58->mB = 0;
                pEm->m4cd = 0;
                pEm->m730 &= ~2;
                break;
            }
            DAT_004b1f58->mpNode = DAT_00556a10.emr_prev_node_get(DAT_004b1f58->mpNode, 3);
        }
        dir = Dir_get(pEm->mPos[0], pEm->mPos[2], DAT_004b1f58->mpNode->mPos[0], DAT_004b1f58->mpNode->mPos[2]);
        Dir_move(&pEm->mDir_y, dir, 128);
        break;
    }
}

#endif
