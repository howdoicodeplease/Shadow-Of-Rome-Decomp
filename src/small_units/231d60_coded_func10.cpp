// coded_func10  0x231d60  (220 B)  from em_controller.cpp
// Group 1/2 fetch team_battle_stone_target_get(g,1/0); a null result returns 0.  Otherwise sets
// the target set/lock flags, stores mpCharacter_target, and initializes the
// lost timer and sight flag when the lock bit is set; returns 1.  The local
// pointer must be uninitialized (retail has no s1=0).  Verified byte-exact.

class classWORK_CORE;

class classEM_CONTROLLER {
public:
    char pad0[0x640];
    classWORK_CORE *mpCtrl_env_class;
    char pad1[0x659 - 0x644];
    signed char mCharacter_target_sight_flag;
    char pad2[0x680 - 0x65a];
    short mTarget_lost_time;
    short mTarget_lost_check_timer;
    char pad3[0x69c - 0x684];
    classWORK_CORE *mpCharacter_target;
    char pad4[0x704 - 0x6a0];
    unsigned short mTarget_set_flag;
    char pad5[2];
    unsigned short mTarget_lock_flag;
};

extern unsigned char DAT_0055f830;
extern "C" int Emc_env_char_group_get__FP14classWORK_CORE(classWORK_CORE *);
extern "C" void *team_battle_stone_target_get__14classCOLOSSEUMFi(void *, int);
extern "C" void *team_battle_stone_lever_get__14classCOLOSSEUMFi(void *, int);

extern "C" int coded_func10__FP18classEM_CONTROLLERiiii(classEM_CONTROLLER *c, int a1, int a2, int a3, int a4)
{
    void *p;
    switch (Emc_env_char_group_get__FP14classWORK_CORE(c->mpCtrl_env_class)) {
    case 1:
        p = team_battle_stone_target_get__14classCOLOSSEUMFi((void *)&DAT_0055f830, 1);
        if (p == 0)
            return 0;
        break;
    case 2:
        p = team_battle_stone_target_get__14classCOLOSSEUMFi((void *)&DAT_0055f830, 0);
        if (p == 0)
            return 0;
        break;
    }
    c->mTarget_set_flag |= 1;
    c->mTarget_lock_flag |= 1;
    c->mpCharacter_target = (classWORK_CORE *)p;
    if (c->mTarget_lock_flag & 1) {
        c->mTarget_lost_check_timer = c->mTarget_lost_time;
        c->mCharacter_target_sight_flag = 1;
    }
    return 1;
}
