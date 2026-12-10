// Recovered from c_enemy_man.cpp: unit_change_model at 0x1d26d0, 1256 bytes.
// Fable clean C

// unit_change_model at 0x1d26d0, 1256 bytes.

#ifndef RECOVERED_UNIT_CHANGE_MODEL_CPP
#define RECOVERED_UNIT_CHANGE_MODEL_CPP

#include "include/vu0.h"

struct WORK_INIT_TBL {
    signed char be_flag;
    unsigned char group;
    unsigned char id;
    unsigned char type;
    unsigned char kind;
    unsigned char set_no;
    char reserved[2];
    signed char free0;
    signed char free1;
    signed char free2;
    signed char free3;
    float pos[3];
    short ang_y;
    char pad[0x1c - 0x1a];
};

struct EMNPC_EQUIP {
    unsigned char id;
    unsigned char type;
    unsigned char kind;
};

struct EMNPC_ATK_PARAM {
    signed char m0;
    signed char m1;
    unsigned short m2;
    signed char m4;
    signed char m5;
    unsigned char m6;
    unsigned char m7;
};

class classWEAPON {
public:
    unsigned char pad0[2];
    unsigned char mId;             // +0x02
};

class classEM_CONTROLLER {
public:
    unsigned char pad0[4];
};

class classEMNPC_EX {
public:
    unsigned char pad0[5];
    unsigned char m5;              // +0x05
    unsigned char pad6[0x10 - 6];
    unsigned char m10;             // +0x10
    unsigned char m11;             // +0x11
    unsigned char pad12[0x380 - 0x12];
    short m380;                    // +0x380
    short m382;                    // +0x382
    unsigned char pad384[0x3a6 - 0x384];
    short m3a6;                    // +0x3a6
    unsigned char pad3a8[0x450 - 0x3a8];
    unsigned char m450;            // +0x450
    unsigned char m451;            // +0x451
    unsigned char m452;            // +0x452
    unsigned char pad453[0x4d3 - 0x453];
    signed char m4d3;              // +0x4d3
    unsigned char pad4d4[0x5b0 - 0x4d4];
    EMNPC_ATK_PARAM m5b0[4];       // +0x5b0
    signed char m5d0;              // +0x5d0
    signed char m5d1;              // +0x5d1
    unsigned char pad5d2[0x5d4 - 0x5d2];
    signed char m5d4;              // +0x5d4
    unsigned char pad5d5[0x662 - 0x5d5];
    short m662;                    // +0x662
    unsigned char pad664[0x6f0 - 0x664];
    unsigned int m6f0;             // +0x6f0
    unsigned char pad6f4[0x6f9 - 0x6f4];
    unsigned char m6f9;            // +0x6f9
    unsigned char pad6fa[0x700 - 0x6fa];
    unsigned long m700;            // +0x700
    unsigned long m708;            // +0x708
    unsigned int m710;             // +0x710
    unsigned int m714;             // +0x714
    short m718;                    // +0x718
    unsigned short m71a;           // +0x71a
    unsigned char pad71c[0x757 - 0x71c];
    signed char m757;              // +0x757
    short m758;                    // +0x758
    unsigned char pad75a[0x764 - 0x75a];
    unsigned int m764;             // +0x764
    unsigned char pad768[0x77c - 0x768];
    signed char m77c;              // +0x77c
    unsigned char pad77d[0x7c4 - 0x77d];
    signed char m7c4;              // +0x7c4
    signed char m7c5;              // +0x7c5
    unsigned char pad7c6[0xa00 - 0x7c6];
    classEM_CONTROLLER *mpCtrl;    // +0xa00
};

class classEMNPC_UNIT {
public:
    unsigned char m0;
    unsigned char mGroup;          // +0x01
    unsigned char mId;             // +0x02
    unsigned char mType;           // +0x03
    unsigned char mKind;           // +0x04
    unsigned char mSet_no;         // +0x05
    unsigned char pad6[0x10 - 6];
    unsigned char m10;             // +0x10
    unsigned char m11;             // +0x11
    unsigned char pad12[0x20 - 0x12];
    unsigned long m20;             // +0x20
    unsigned char pad28[0x30 - 0x28];
    unsigned long m30;             // +0x30
    unsigned char pad38[0x40 - 0x38];
    short m40;                     // +0x40
    short m42;                     // +0x42
    unsigned char pad44[0x50 - 0x44];
    sceVu0FVECTOR mPos;            // +0x50
    short mAng_y;                  // +0x60
    unsigned char pad62[0x84 - 0x62];
    unsigned char m84;             // +0x84
    unsigned char m85;             // +0x85
    unsigned char m86;             // +0x86
    signed char m87;               // +0x87
    unsigned char pad88[0x90 - 0x88];
    classEM_CONTROLLER mCtrl;      // +0x90
    unsigned char pad94[0xc60 - 0x94];
    unsigned int mc60;             // +0xc60
    unsigned int mc64;             // +0xc64
    unsigned char padc68[0xcac - 0xc68];
    unsigned short mEquip_flag;    // +0xcac
    EMNPC_EQUIP mEquip[6];         // +0xcae
    unsigned char padcc0[0xcc4 - 0xcc0];
    EMNPC_ATK_PARAM mcc4[4];       // +0xcc4
    signed char mce4;              // +0xce4
    signed char mce5;              // +0xce5
    short mce6;                    // +0xce6
    signed char mce8;              // +0xce8
    signed char mce9;              // +0xce9
    signed char mcea;              // +0xcea
    unsigned char padceb[0xcee - 0xceb];
    unsigned short mcee;           // +0xcee
    short mcf0;                    // +0xcf0
    short mcf2;                    // +0xcf2
    unsigned int mcf4;             // +0xcf4
    unsigned int mcf8;             // +0xcf8
};

inline void atk_copy(EMNPC_ATK_PARAM *d, EMNPC_ATK_PARAM *s)
{
 d->m0 = s->m0; d->m1 = s->m1; d->m2 = s->m2; d->m4 = s->m4; d->m5 = s->m5; { unsigned char a = s->m6; unsigned char b = s->m7; d->m6 = a; d->m7 = b; }
}

class classENEMY_MAN {
public:
    classEMNPC_EX * unit_change_model(classEMNPC_UNIT * pUnit);
};

extern int DAT_004c8a60;
extern int DAT_00556a10;
extern int DAT_004e69e0;
extern int DAT_004e7f54[];
extern int DAT_004e7fcc[];

extern "C" int blank_adj(classEMNPC_UNIT *);
extern "C" int Adj_scr_floor_height_check(void *, float *, float *, void *);
extern "C" void *indicate_area_check(void *, float *, int, int);
extern "C" int indicate_exclude_vec_get(void *, void *, float *);
extern "C" classEMNPC_EX *malloc(void *, unsigned int, unsigned int, unsigned int, unsigned int);
extern "C" void work_group_init(void *, classEMNPC_EX *, WORK_INIT_TBL *);
extern "C" unsigned long continue_condition_calc(classEMNPC_UNIT *, unsigned long, int);
extern "C" classWEAPON *weapon_equip(classEMNPC_EX *, int, int, int, int, void *, int);
extern "C" short com_wep_motion_id_get(classEMNPC_EX *, int);
extern "C" void ctrl_env_set(classEM_CONTROLLER *, int, classEMNPC_EX *);
extern "C" void target_protect(classEM_CONTROLLER *);
extern "C" void into_local(classEMNPC_UNIT *);

classEMNPC_EX * classENEMY_MAN::unit_change_model(classEMNPC_UNIT * pUnit)
{
    classEMNPC_EX * pEm;
    classWEAPON * pWep_rh;
    WORK_INIT_TBL tbl;
    void * pIarea;
    sceVu0FVECTOR fpos;
    sceVu0FVECTOR ckpos;
    EMNPC_ATK_PARAM * pDst;
    EMNPC_ATK_PARAM * pSrc;
    int i;

    pWep_rh = 0;
    blank_adj(pUnit);
    tbl.group = pUnit->mGroup - 64;
    tbl.id = pUnit->mId;
    tbl.type = pUnit->mType;
    tbl.kind = pUnit->mKind;
    tbl.set_no = pUnit->mSet_no;
    tbl.free0 = 0;
    tbl.free1 = 0;
    tbl.free2 = 0;
    tbl.free3 = 0;
    tbl.pos[0] = pUnit->mPos[0];
    tbl.pos[1] = pUnit->mPos[1];
    tbl.pos[2] = pUnit->mPos[2];
    tbl.ang_y = pUnit->mAng_y;
    sceVu0CopyVector(ckpos, pUnit->mPos);
    pUnit->mPos[1] += 100.0f;
    if (Adj_scr_floor_height_check(&DAT_004c8a60, pUnit->mPos, fpos, 0)) {
        tbl.pos[1] = fpos[1];
        ckpos[1] = fpos[1];
    }
    pIarea = indicate_area_check(&DAT_00556a10, ckpos, 2, 3);
    if (pIarea && indicate_exclude_vec_get(&DAT_00556a10, pIarea, fpos)) {
        tbl.pos[0] += fpos[0];
        tbl.pos[1] += fpos[1];
        tbl.pos[2] += fpos[2];
    }
    pEm = malloc(&DAT_004e69e0, tbl.group, tbl.id, tbl.type, tbl.kind);
    if (!pEm) return 0;
    work_group_init(&DAT_004e69e0, pEm, &tbl);
    pEm->m6f9 = 1;
    pEm->mpCtrl = &pUnit->mCtrl;
    pEm->m700 = continue_condition_calc(pUnit, pUnit->m20, 0);
    pEm->m708 = continue_condition_calc(pUnit, pUnit->m30, 1);
    pEm->m380 = pUnit->m40;
    pEm->m382 = pUnit->m42;
    pEm->m5 = pUnit->mSet_no;
    pEm->m450 = pUnit->m84;
    pEm->m451 = pUnit->m85;
    pEm->m452 = pUnit->m86;
    pEm->m11 = pUnit->m11;
    pEm->m710 = pUnit->mc60;
    pEm->m714 = pUnit->mc64;
    pEm->m10 = pUnit->m10;
    pEm->m4d3 = pUnit->m87 | 0x80;
    if (pUnit->mEquip_flag & 1)
        pWep_rh = weapon_equip(pEm, pUnit->mEquip[0].id, pUnit->mEquip[0].type, pUnit->mEquip[0].kind, 0, 0, -1);
    if (pUnit->mEquip_flag & 2)
        weapon_equip(pEm, pUnit->mEquip[1].id, pUnit->mEquip[1].type, pUnit->mEquip[1].kind, 1, 0, -1);
    if (pUnit->mEquip_flag & 0x40)
        weapon_equip(pEm, pUnit->mEquip[2].id, pUnit->mEquip[2].type, pUnit->mEquip[2].kind, 6, 0, -1);
    if (pUnit->mEquip_flag & 0x80)
        weapon_equip(pEm, pUnit->mEquip[3].id, pUnit->mEquip[3].type, pUnit->mEquip[3].kind, 7, 0, -1);
    if (pUnit->mEquip_flag & 0x400)
        weapon_equip(pEm, pUnit->mEquip[4].id, pUnit->mEquip[4].type, pUnit->mEquip[4].kind, 10, 0, -1);
    if (pUnit->mEquip_flag & 0x800)
        weapon_equip(pEm, pUnit->mEquip[5].id, pUnit->mEquip[5].type, pUnit->mEquip[5].kind, 11, 0, -1);
    pSrc = pUnit->mcc4;
    pDst = pEm->m5b0;
    for (i = 0; i < 4; i++)
        atk_copy(pDst++, pSrc++);
    pEm->m5d0 = pUnit->mce4;
    pEm->m5d1 = pUnit->mce5;
    pEm->m5d4 = pUnit->mcea;
    pEm->m757 = pUnit->mce8;
    pEm->m758 = pUnit->mce6;
    pEm->m77c = pUnit->mce9;
    pEm->m6f0 = ~pUnit->mcf4;
    pEm->m764 = pUnit->mcf8;
    pEm->m662 = pUnit->mcf0;
    pEm->m3a6 = pUnit->mcf2;
    if (pEm->m710 & 0x40) {
        pEm->m718 = -1;
        if (pWep_rh) pEm->m718 = com_wep_motion_id_get(pEm, pWep_rh->mId);
        pEm->m71a = pUnit->mcee;
        pUnit->mc60 &= ~0x40;
    }
    ctrl_env_set(&pUnit->mCtrl, 1, pEm);
    target_protect(&pUnit->mCtrl);
    into_local(pUnit);
    if (!pEm->m7c4) {
        DAT_004e7f54[pEm->m450]++;
        pEm->m7c4 = 1;
    }
    if (!pEm->m7c5) {
        DAT_004e7fcc[pEm->m450]++;
        pEm->m7c5 = 1;
    }
    return pEm;
}

#endif
