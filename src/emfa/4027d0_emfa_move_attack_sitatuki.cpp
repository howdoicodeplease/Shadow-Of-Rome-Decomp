class classWEAPON;

struct WEP {
    char pad0[0xe0];
    char *mpParts;
    char pade4[0x4e8 - 0xe4];
    unsigned long m4e8;
};

struct TARGET {
    char pad0[0x30];
    unsigned long mCondition2;
};

struct EMFA_FREE {
    classWEAPON *mpWep;             // +0x0
    int m4;
    float mDist;                    // +0x8
    short mc;
    short me;
    char pad10[0x16 - 0x10];
    unsigned char mLook;            // +0x16
    unsigned char m17;
};

class classMOTION_SPLINE {
public:
    virtual void v0();
    virtual int end_check(unsigned int);
    virtual void set(int, int);
    unsigned int frame_no_get(unsigned int);
    unsigned int seq_get(unsigned int);
    unsigned int seq_old_get(unsigned int);
    void frame_add_set(int, unsigned int);
};

class classEMNPC_EX {
public:
    char pad0[0x20];
    unsigned long mCondition;
    char pad28[0x30 - 0x28];
    unsigned long mCondition2;
    char pad38[0x90 - 0x38];
    float mPos[4];
    char padA0[0xb2 - 0xa0];
    short mB2;
    char pad2[0x21c - 0xb4];
    classMOTION_SPLINE *mpMotion_spline;
    char pad220[0x270 - 0x220];
    short mTimer;
    char pad272[0x514 - 0x272];
    TARGET *mpTarget;
    char pad518[0x51c - 0x518];
    WEP *m51c;
    WEP *m520;
    char pad524[0x651 - 0x524];
    unsigned char m651;
    char pad652[0x71d - 0x652];
    unsigned char m71d;
    char pad71e[0x738 - 0x71e];
    unsigned char mEmnpc_rno0;
    unsigned char mEmnpc_rno1;
    unsigned char mEmnpc_rno2;
    unsigned char mEmnpc_rno3;
    char pad73c[0x9a0 - 0x73c];
    EMFA_FREE mFree;
};

extern "C" void com_attack_param_init(classEMNPC_EX *, int, int);
extern "C" int com_wep_ex_motion_calc(classEMNPC_EX *, int);
extern "C" void com_wep_ex_motion_set(classEMNPC_EX *, int, int);
extern "C" void com_attack_param_set(classEMNPC_EX *);
extern "C" int Dir_move(short *, short, short);
extern "C" void Set_tbl_efc_pos(unsigned short, unsigned short, unsigned int, float *);
extern "C" void Set_hit_particle(float *);
extern "C" void se_call(unsigned int, unsigned int, float *, unsigned int, signed char, unsigned char);

static unsigned char emfa_wep_type_ck(classEMNPC_EX *pEm)
{
    WEP *pWep_rh = pEm->m51c;
    WEP *pWep_lh = pEm->m520;
    unsigned char result;
    if (pWep_rh != 0) {
        if ((pWep_rh->m4e8 & (4UL << 48)) != 0)
            result = 3;
        else if ((pWep_rh->m4e8 & (8UL << 48)) != 0)
            result = 4;
        else
            result = 2;
    }
    else if (pWep_lh != 0)
        result = 1;
    else
        result = 0;
    return result;
}

unsigned char emfa_move_attack_sitatuki(classEMNPC_EX *pEm)
{
    EMFA_FREE *pFree = &pEm->mFree;

    pEm->m651 = 1;
    pEm->mCondition |= 0x40000000;
    switch (pEm->mEmnpc_rno2) {
    case 0:
        pEm->mTimer = 180;
        pEm->mEmnpc_rno2++;
    case 1: {
        EMFA_FREE *p;
        unsigned char end;
        if (pEm->mTimer != 0)
            pEm->mTimer--;
        else
            return 1;
        pEm->mCondition |= 8;
        p = &pEm->mFree;
        switch (pEm->mEmnpc_rno3) {
        case 0:
            p->m17 = 1;
            com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
            pEm->mpMotion_spline->set(0xa02, 64);
            pEm->mEmnpc_rno3++;
            break;
        case 1:
            if (p->mDist < 130.0f) {
                end = 1;
                goto check;
            }
            pEm->mpMotion_spline->end_check(0);
            break;
        }
        Dir_move(&pEm->mB2, p->mc, 80);
        end = 0;
    check:
        if (end) {
            int a, b, mot;
            pEm->mCondition |= 0x80000000UL;
            pFree->m17 = 0;
            pEm->m71d = 0;
            com_wep_ex_motion_set(pEm, com_wep_ex_motion_calc(pEm, 0), 0);
            pEm->mEmnpc_rno3 = 0;
            switch (emfa_wep_type_ck(pEm)) {
            case 0:
            case 1:
                a = 0;
                b = 6;
                mot = 62;
                break;
            case 2:
                mot = 92;
                a = 1;
                b = 5;
                break;
            case 3:
                a = 1;
                b = 5;
                mot = 92;
                break;
            case 4:
                a = 1;
                pEm->mEmnpc_rno3 = 1;
                b = 5;
                mot = 92;
                break;
            default:
                com_wep_ex_motion_set(pEm, 4, 186);
                a = 0;
                b = 2;
                mot = 62;
                break;
            }
            pEm->mCondition |= 2;
            com_attack_param_init(pEm, a, b);
            pEm->mpMotion_spline->set(mot | 0xa00, 64);
            pEm->mEmnpc_rno2++;
        }
        if (pEm->mpTarget && !(pEm->mpTarget->mCondition2 & 8)) return 1;
        break;
    }
    case 2:
        if (pEm->mpMotion_spline->seq_old_get(0) & 0xc0000000) {
            pEm->mEmnpc_rno2++;
            pEm->mTimer = 20;
        }
        else {
            pEm->mTimer = 20;
        }
    case 3:
        if (pEm->mEmnpc_rno2 == 2) {
            if (pEm->mTimer == 0) {
                if (pEm->mpTarget && !(pEm->mpTarget->mCondition2 & 8)) return 1;
            }
            else {
                pEm->mTimer--;
            }
        }
        switch (pEm->mEmnpc_rno3) {
        case 1:
            pEm->mCondition2 |= 0x1000000000000UL;
            if (pEm->mpMotion_spline->frame_no_get(0) == 46) {
                Set_tbl_efc_pos(5, 0, 0x8000, (float *)(pEm->m51c->mpParts + 0xf0));
                Set_hit_particle((float *)(pEm->m51c->mpParts + 0xf0));
            }
            break;
        }
        if (pEm->m71d & 0x10) {
            se_call(0x29fa0900, (unsigned int)pEm, pEm->mPos, 0, 0, 0);
            pEm->m71d = 0;
        }
        if (pEm->mpMotion_spline->end_check(0)) {
            pEm->mpMotion_spline->frame_add_set(0, 0);
            return 1;
        }
        break;
    }
    com_attack_param_set(pEm);
    if ((pEm->mpMotion_spline->seq_get(0) & 0x800000) == 0)
        Dir_move(&pEm->mB2, pFree->mc, 64);
    return 0;
}
