// coded_func14  0x231a40  (132 B)  from em_controller.cpp
// Switches on Emc_env_char_group_get(mpCtrl_env_class): 1 calls rel_indicate_area_clear(0x556a10,4,1,class), 2 calls it with 0; returns 0.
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
    unsigned short mTarget_lock_flag;
};

extern unsigned char DAT_0055f830;
extern unsigned char DAT_00556a10;
extern "C" int Emc_env_char_group_get__FP14classWORK_CORE(classWORK_CORE *);
extern "C" void rel_indicate_area_clear__15classENEMY_PLOTFiiP14classCHARACTER(void *, int, int, void *);
extern "C" void *team_battle_next_stone_get__14classCOLOSSEUMFv(void *);

extern "C" int coded_func14__FP18classEM_CONTROLLERiiii(classEM_CONTROLLER *c,
                                                          int a1, int a2, int a3, int a4)
{
    switch (Emc_env_char_group_get__FP14classWORK_CORE(c->mpCtrl_env_class)) {
    case 1:
        rel_indicate_area_clear__15classENEMY_PLOTFiiP14classCHARACTER(
            (void *)&DAT_00556a10, 4, 1, c->mpCtrl_env_class);
        break;
    case 2:
        rel_indicate_area_clear__15classENEMY_PLOTFiiP14classCHARACTER(
            (void *)&DAT_00556a10, 4, 0, c->mpCtrl_env_class);
        break;
    }
    return 0;
}
