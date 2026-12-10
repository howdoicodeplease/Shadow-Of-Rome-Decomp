// Recovered from em31.cpp: Em31_init at 0x3aa820, 364 bytes.
// small thread clean C

#ifndef RECOVERED_EM31_INIT_CPP
#define RECOVERED_EM31_INIT_CPP

// Em31_init  0x3aa820  (364 bytes)  from em31.cpp
// Sets up enemy 31: points the shared em31 work at this enemy's extension,
// runs the human init, installs the em31 callbacks, takes course 0 from the
// enemy plot, sets the control and attribute bits, clears the seven hit
// works' +0x60 field, finishes the human init, targets player 0 and resets
// the HP bar.

class classEMNPC_EX;
class classPLAYER;
struct EMPLOT_EMR_COURSE_WORK;

struct HIT_WORK {
    unsigned char _pad_0[0x60];
    int m60;                        // +0x60
};

class classHIT {
public:
    HIT_WORK *get_hit_work_adr(int no);
};

class classWORK_MAN {
public:
    classPLAYER *get_pl_work_adr(int no, float (*pos)[4]);
};

class classENEMY_PLOT {
public:
    EMPLOT_EMR_COURSE_WORK *course_work_get_id(int id);
};

struct EM31_WORK {
    unsigned char _pad_0[0x24];
    EMPLOT_EMR_COURSE_WORK *mpCourse; // +0x24
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x430];
    classHIT mHit;                  // +0x430
    unsigned char _pad_431[0x448 - 0x431];
    unsigned long mAttribute;       // +0x448
    unsigned char _pad_450[0x514 - 0x450];
    classPLAYER *mpTarget;          // +0x514
    unsigned char _pad_518[0x67c - 0x518];
    signed char mNo_fall_damage_flag; // +0x67c
    unsigned char _pad_67d[0x698 - 0x67d];
    void (*mpMove_func_adr)(classEMNPC_CORE *);       // +0x698
    void (*mpDamage_func_adr)(classEMNPC_EX *);       // +0x69c
    void (*mpDie_func_adr)(classEMNPC_EX *);          // +0x6a0
    unsigned char _pad_6a4[0x6b8 - 0x6a4];
    void (*mpAfter_prog_adr)(classEMNPC_CORE *);      // +0x6b8
    unsigned char _pad_6bc[0x6c8 - 0x6bc];
    void (*mpDamage_set_func_adr)(classEMNPC_EX *, int); // +0x6c8
    unsigned char _pad_6cc[0x710 - 0x6cc];
    unsigned int mCtrl_attr;        // +0x710
    unsigned int mCtrl_attr2;       // +0x714
    unsigned char _pad_718[0x75e - 0x718];
    signed char mChop_type_keep;    // +0x75e
    unsigned char _pad_75f[0x9a0 - 0x75f];
    EM31_WORK mEm31;                // +0x9a0
};

class classEMNPC_EX : public classEMNPC_CORE {
};

extern classWORK_MAN DAT_004e69e0;
extern classENEMY_PLOT DAT_00556a10;
extern EM31_WORK *DAT_004b1f4c __attribute__((section(".sdata")));

void Human_init(classEMNPC_EX *);
void Human_init_last(classEMNPC_EX *);
void Hp_bar_init(unsigned char);
void em31_move(classEMNPC_CORE *);
void em31_damage(classEMNPC_EX *);
void em31_damage_set(classEMNPC_EX *, int);
void em31_die(classEMNPC_EX *);
void em31_last_func(classEMNPC_CORE *);

void Em31_init(classEMNPC_CORE *pEm)
{
    classEMNPC_EX *pEm31;
    classPLAYER *pPl;

    pEm31 = (classEMNPC_EX *)pEm;
    DAT_004b1f4c = &pEm31->mEm31;
    pPl = DAT_004e69e0.get_pl_work_adr(0, 0);
    Human_init(pEm31);
    pEm31->mpMove_func_adr = em31_move;
    pEm31->mpDamage_func_adr = em31_damage;
    pEm31->mpDamage_set_func_adr = em31_damage_set;
    pEm31->mpDie_func_adr = em31_die;
    pEm31->mpAfter_prog_adr = em31_last_func;
    DAT_004b1f4c->mpCourse = DAT_00556a10.course_work_get_id(0);
    pEm31->mCtrl_attr &= 0xfff7ffff;
    pEm31->mCtrl_attr2 |= 1;
    pEm31->mAttribute |= 0x77000000000;
    pEm31->mNo_fall_damage_flag = 1;
    pEm31->mChop_type_keep = -1;
    pEm31->mHit.get_hit_work_adr(0)->m60 = 0;
    pEm31->mHit.get_hit_work_adr(1)->m60 = 0;
    pEm31->mHit.get_hit_work_adr(2)->m60 = 0;
    pEm31->mHit.get_hit_work_adr(3)->m60 = 0;
    pEm31->mHit.get_hit_work_adr(4)->m60 = 0;
    pEm31->mHit.get_hit_work_adr(5)->m60 = 0;
    pEm31->mHit.get_hit_work_adr(6)->m60 = 0;
    Human_init_last(pEm31);
    pEm31->mpTarget = pPl;
    Hp_bar_init(1);
}

#endif
