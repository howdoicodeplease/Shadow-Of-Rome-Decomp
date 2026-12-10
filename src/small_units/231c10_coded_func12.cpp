// coded_func12  0x231c10  (136 B)  from em_controller.cpp
// team_battle_next_stone_get(0x55f830) gate; on non-null sets mTarget_set_flag/mTarget_lock_flag bit 0, stores mpCharacter_target, and when the lock bit is set copies mTarget_lost_time to the check timer and sets the sight flag; returns 1, else 0.
// The classEM_CONTROLLER layout needs the 2-byte gap before mTarget_lock_flag
// at +0x708.  Verified byte-exact.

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
extern unsigned char DAT_00556a10;
extern "C" int Emc_env_char_group_get__FP14classWORK_CORE(classWORK_CORE *);
extern "C" void rel_indicate_area_clear__15classENEMY_PLOTFiiP14classCHARACTER(void *, int, int, void *);
extern "C" void *team_battle_next_stone_get__14classCOLOSSEUMFv(void *);

extern "C" int coded_func12__FP18classEM_CONTROLLERiiii(classEM_CONTROLLER *c,
                                                          int a1, int a2, int a3, int a4)
{
    classWORK_CORE *p = (classWORK_CORE *)team_battle_next_stone_get__14classCOLOSSEUMFv(
        (void *)&DAT_0055f830);
    if (p == 0)
        return 0;
    c->mTarget_set_flag |= 1;
    c->mTarget_lock_flag |= 1;
    c->mpCharacter_target = p;
    if (c->mTarget_lock_flag & 1) {
        c->mTarget_lost_check_timer = c->mTarget_lost_time;
        c->mCharacter_target_sight_flag = 1;
    }
    return 1;
}
