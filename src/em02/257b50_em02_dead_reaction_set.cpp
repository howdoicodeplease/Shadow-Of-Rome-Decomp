// Recovered from em02.cpp: em02_dead_reaction_set at 0x257b50, 756 bytes.
// big10 clean C

#ifndef RECOVERED_EM02_DEAD_REACTION_SET_CPP
#define RECOVERED_EM02_DEAD_REACTION_SET_CPP

// em02_dead_reaction_set  0x257b50  (756 bytes)
// from em02.cpp.  Death reaction of em02 for a damage id: chop off a part
// (with a blood effect for the arms) or fall back to a plain damage motion.

struct PARTS_INFO {
    unsigned char _pad_0[4];
    unsigned char mJoint_r;         // +0x4
    unsigned char mJoint_l;         // +0x5
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[8];
    unsigned char mType;            // +0x8
    unsigned char mSub;             // +0x9
    unsigned char _pad_a[0x26];
    unsigned long mCondition2;      // +0x30
    unsigned char _pad_38[0xa8];
    float (*mpBase)[4][4];          // +0xe0
    unsigned char _pad_e4[0x374];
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
    int m738;                       // +0x738
    unsigned char _pad_73c[0x1e];
    short m75a;                     // +0x75a
    int dead_chop_type_get(void);
    void *dead_chop_set(int chop_type, unsigned int rest_flag);
    void chop_parts_disp_off2(void);
};

class classEMNPC_EX : public classEMNPC_CORE {
};

extern PARTS_INFO **DAT_00432c40[];
extern unsigned char DAT_00551403;

void Human_com_damage_set(classEMNPC_EX *pEm, int a, int b, int c, int d, int e);
extern void Set_all_tbl_efc_pos(unsigned short, unsigned int, float *);

int em02_dead_reaction_set(classEMNPC_EX *pEm, int dmg_id)
{
    int chop_id;
    unsigned int mask;

    switch (dmg_id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 15:
        chop_id = pEm->dead_chop_type_get();
        if (chop_id == -1 || !(pEm->m458 & 0x70000000)) {
            pEm->m71e = 3;
            Human_com_damage_set(pEm, 45, pEm->m46e % 3, pEm->m75a, 10, 0);
            pEm->m738 = 0;
            return 1;
        }
        pEm->mCondition2 |= 0x4000000000ULL;
        switch (chop_id) {
        case 0:
            mask = 4;
            pEm->dead_chop_set(chop_id, pEm->m6e8 & mask);
            break;
        case 1:
            mask = 1;
            if (!(DAT_00551403 & 1))
                Set_all_tbl_efc_pos(35, 1024, pEm->mpBase[DAT_00432c40[pEm->mType][pEm->mSub]->mJoint_r][3]);
            break;
        case 2:
            mask = 2;
            if (!(DAT_00551403 & 1))
                Set_all_tbl_efc_pos(35, 1024, pEm->mpBase[DAT_00432c40[pEm->mType][pEm->mSub]->mJoint_l][3]);
            break;
        case 3:
            mask = 15;
            pEm->dead_chop_set(chop_id, pEm->m6e8 & mask);
            break;
        }
        pEm->m6e8 &= ~mask;
        pEm->chop_parts_disp_off2();
        pEm->m4cd = 10;
        break;
    case 5:
        pEm->m71e = 3;
        break;
    case 16:
    case 18:
    case 19:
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
