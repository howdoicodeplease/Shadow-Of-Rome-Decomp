// Recovered from emf0.cpp: emf002_dead_reaction_set at 0x321320, 912 bytes.
// tooling clean C


#ifndef RECOVERED_EMF002_DEAD_REACTION_SET_CPP
#define RECOVERED_EMF002_DEAD_REACTION_SET_CPP

// emf002_dead_reaction_set  0x321320  (912 bytes)
// from emf0.cpp.  Death reaction of emf002 for a damage id: chop off a
// part (head or body), or for the arms only spray an effect at the arm's
// model part; a plain damage motion when nothing can be chopped.

struct MODEL_PARTS {
    unsigned char _pad_0[0x30];
    float mPos[4];                  // +0x30
};

struct PARTS_TBL {
    unsigned char _pad_0[4];
    unsigned char mArm_l;           // +0x4
    unsigned char mArm_r;           // +0x5
};

class classCHARACTER {
public:
    unsigned char _pad_0[1];
    unsigned char m1;               // +0x1
    unsigned char m2;               // +0x2
    unsigned char m3;               // +0x3
    unsigned char m4;               // +0x4
    unsigned char _pad_5[3];
    unsigned char m8;               // +0x8
    unsigned char m9;               // +0x9
    unsigned char _pad_a[6];
    unsigned char m10;              // +0x10
    unsigned char _pad_11[5];
    unsigned char m16;              // +0x16
    unsigned char _pad_17[1];
    unsigned char m18;              // +0x18
    unsigned char m19;              // +0x19
    unsigned char m1a;              // +0x1a
    unsigned char m1b;              // +0x1b
    unsigned char _pad_1c[0x14];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0xe0 - 0x38];
    MODEL_PARTS *mpModel;           // +0xe0
    unsigned char _pad_e4[0x458 - 0xe4];
    unsigned long m458;             // +0x458
    unsigned char _pad_460[0xe];
    unsigned char m46e;             // +0x46e
    unsigned char _pad_46f[0x5e];
    unsigned char m4cd;             // +0x4cd
    unsigned char _pad_4ce[0x21a];
    unsigned int m6e8;              // +0x6e8
    unsigned char _pad_6ec[0x32];
    unsigned char m71e;             // +0x71e
    unsigned char _pad_71f[0x19];
    unsigned char m738;             // +0x738
    void com_damage_init(int id, int type, int timer, int muteki_flag, signed char kind);
};

class classEMNPC_CORE : public classCHARACTER {
public:
    int dead_chop_type_get(void);
    void *dead_chop_set(int chop_type, unsigned int rest_flag);
    void chop_parts_disp_off2(void);
};

extern PARTS_TBL **DAT_00432c40[];
extern unsigned char DAT_00551403;
extern "C" void Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);

static inline void chop_set(classEMNPC_CORE *pEm, int chop_id, unsigned int rest_flag)
{
    pEm->m1 = pEm->m18;
    pEm->m2 = pEm->m19;
    pEm->m3 = pEm->m1a;
    pEm->m4 = pEm->m1b;
    pEm->dead_chop_set(chop_id, rest_flag);
    pEm->m1 = 2;
    pEm->m2 = 240;
    pEm->m3 = 0;
    pEm->m4 = 0;
}

int emf002_dead_reaction_set(classEMNPC_CORE *pEm, int dmg_id)
{
    int chop_id;
    unsigned int mask;

    switch (dmg_id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 15:
        chop_id = pEm->dead_chop_type_get();
        if (chop_id == -1 || !(pEm->m458 & 0x70000000)) {
            if (pEm->m10 == 3) {
                pEm->com_damage_init(3, pEm->m46e % 3, 0, 6, 0);
                pEm->m16 = 0;
                pEm->m738 = 0;
            }
            break;
        }
        pEm->mCondition2 |= 0x4000000000ULL;
        switch (chop_id) {
        case 0:
            mask = 4;
            chop_set(pEm, chop_id, pEm->m6e8 & 4);
            break;
        case 1:
            mask = 1;
            if (!(DAT_00551403 & 1))
                Set_all_tbl_efc_pos(35, 1024, pEm->mpModel[DAT_00432c40[pEm->m8][pEm->m9]->mArm_l].mPos);
            break;
        case 2:
            mask = 2;
            if (!(DAT_00551403 & 1))
                Set_all_tbl_efc_pos(35, 1024, pEm->mpModel[DAT_00432c40[pEm->m8][pEm->m9]->mArm_r].mPos);
            break;
        case 3:
            mask = 15;
            chop_set(pEm, chop_id, pEm->m6e8 & 15);
            break;
        }
        pEm->m6e8 &= ~mask;
        pEm->chop_parts_disp_off2();
        pEm->m4cd = 10;
        break;
    case 4:
        if ((pEm->m10 & 0xf) == 3) {
            pEm->com_damage_init(4, 0, 0, 6, 0);
            pEm->m16 = 0;
            pEm->m738 = 0;
        }
        break;
    case 5:
        pEm->m71e = 3;
        break;
    case 16:
    case 19:
    case 18:
    case 20:
    case 8:
    case 9:
    case 6:
    case 7:
    case 10:
    case 11:
    case 12:
    case 13:
    case 32:
    case 128:
        break;
    }
    return 0;
}

#endif
