// Recovered from npc11.cpp: Npc11_init at 0x3d3300, 300 bytes.
// big10 clean C

#ifndef RECOVERED_NPC11_INIT_CPP
#define RECOVERED_NPC11_INIT_CPP

// Recovered from npc11.cpp: Npc11_init at 0x3d3300.
#ifndef RECOVERED_Npc11_init_CPP
#define RECOVERED_Npc11_init_CPP

class classEM_CTRLCODE;

struct HIT_WORK {
    unsigned char _pad_0[0x30];
    float m30;                      // +0x30
};

class classLOCKON {
public:
    unsigned char _pad_0[12];
};

class classEMNPC_CORE {
public:
    unsigned char _pad_0[0x380];
    short mLife_max;                // +0x380
    short mLife;                    // +0x382
    unsigned char _pad_384[0x43c - 0x384];
    classLOCKON mLockon;            // +0x43c
    unsigned char _pad_448[0x69c - 0x448];
    void *mpDamage_func_adr;        // +0x69c
    void *mpDie_func_adr;           // +0x6a0
    unsigned char _pad_6a4[8];
    void *mpFall_func_adr;          // +0x6ac
    unsigned char _pad_6b0[0x6c8 - 0x6b0];
    void *mpDamage_set_func_adr;    // +0x6c8
    unsigned char _pad_6cc[0x6f9 - 0x6cc];
    signed char mUnit_link_flag;    // +0x6f9
    unsigned char _pad_6fa[0x710 - 0x6fa];
    unsigned int mCtrl_attr;        // +0x710
    unsigned char _pad_714[0x7dc - 0x714];
    float mDown_adj_obj_size_y;     // +0x7dc
    unsigned char _pad_7e0[0xa24 - 0x7e0];
    int mLadder_mot_id;             // +0xa24
};

extern unsigned char DAT_004be304;
extern unsigned short DAT_004be2e8;
extern unsigned char DAT_004b1acc[];

extern "C" void Npc01_init(classEMNPC_CORE *);
extern "C" void Human_motion_set_func_entry(classEMNPC_CORE *, void *);
extern "C" void Human_action_ex_func_entry(classEMNPC_CORE *, void *);
extern "C" void NPC_Gauge_on(unsigned char);
extern "C" void Hp_bar_init(unsigned char);
extern "C" HIT_WORK *get_hit_work_adr(classLOCKON *, int);

extern "C" void npc11_mot_set(void);
extern "C" void npc11_action_ex_entrypoint(void);
extern "C" void npc11_damage(void);
extern "C" void npc11_damage_set(void);
extern "C" void npc11_die(void);
extern "C" void npc11_fall(void);

void Npc11_init(classEMNPC_CORE *pEm)
{
    HIT_WORK *pHit;

    Npc01_init(pEm);
    Human_motion_set_func_entry(pEm, (void *)npc11_mot_set);
    Human_action_ex_func_entry(pEm, (void *)npc11_action_ex_entrypoint);

    pEm->mpDamage_func_adr = (void *)npc11_damage;
    pEm->mpDamage_set_func_adr = (void *)npc11_damage_set;
    pEm->mpDie_func_adr = (void *)npc11_die;
    pEm->mpFall_func_adr = (void *)npc11_fall;
    pEm->mLadder_mot_id = 246;

    if (pEm->mUnit_link_flag == 0) {
        pEm->mLife = pEm->mLife_max = pEm->mLife_max * DAT_004b1acc[DAT_004be304] / 100;
    }
    pEm->mCtrl_attr |= 0x10000;
    if (DAT_004be2e8 == 258) {
        NPC_Gauge_on(2);
    }
    Hp_bar_init(1);
    pHit = get_hit_work_adr(&pEm->mLockon, 0);
    if (pHit) {
        pHit->m30 = 300.0f;
    }
    pEm->mDown_adj_obj_size_y = 0.2f;
}

#endif

#endif
