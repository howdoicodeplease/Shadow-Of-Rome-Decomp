// coded_func09  0x232320  (248 B)  from em_controller.cpp
// Group 1 uses mpCharacter_target+0x90 (when non-null) with flag 0 and sets
// flag=1; group 2 uses the player+0x90 with flag 1.  The returned area work is
// validated by indicate_area_model_get(...,2,15); when that fails it is cleared.
// team_battle_stone_area_set(flag,work); returns work != 0.  Verified byte-exact.

class classWORK_CORE;

class classEM_CONTROLLER {
public:
    char pad0[0x640];
    classWORK_CORE *mpCtrl_env_class;
    char pad1[0x69c - 0x644];
    classWORK_CORE *mpCharacter_target;
};

extern unsigned char DAT_0055f830;
extern unsigned char DAT_00556a10;
extern void *DAT_004e6e60;
extern "C" int Emc_env_char_group_get__FP14classWORK_CORE(classWORK_CORE *);
extern "C" void *indicate_area_check__15classENEMY_PLOTFPfii(void *, float *, int, int);
extern "C" void *indicate_area_model_get__15classENEMY_PLOTFP25EMPLOT_INDICATE_AREA_WORKii(
    void *, void *, int, int);
extern "C" void team_battle_stone_area_set__14classCOLOSSEUMFiP25EMPLOT_INDICATE_AREA_WORK(
    void *, int, void *);

extern "C" int coded_func09__FP18classEM_CONTROLLERiiii(classEM_CONTROLLER *c,
                                                          int a1, int a2, int a3, int a4)
{
    void *work = 0;
    int flag = 0;
    switch (Emc_env_char_group_get__FP14classWORK_CORE(c->mpCtrl_env_class)) {
    case 1:
        if (c->mpCharacter_target != 0)
            work = indicate_area_check__15classENEMY_PLOTFPfii(
                (void *)&DAT_00556a10,
                (float *)((char *)c->mpCharacter_target + 0x90), 4, 0);
        flag = 1;
        break;
    case 2:
        work = indicate_area_check__15classENEMY_PLOTFPfii(
            (void *)&DAT_00556a10,
            (float *)((char *)DAT_004e6e60 + 0x90), 4, 1);
        break;
    }
    if (work != 0) {
        if (indicate_area_model_get__15classENEMY_PLOTFP25EMPLOT_INDICATE_AREA_WORKii(
                (void *)&DAT_00556a10, work, 2, 15) == 0)
            work = 0;
    }
    team_battle_stone_area_set__14classCOLOSSEUMFiP25EMPLOT_INDICATE_AREA_WORK(
        (void *)&DAT_0055f830, flag, work);
    return work != 0;
}
