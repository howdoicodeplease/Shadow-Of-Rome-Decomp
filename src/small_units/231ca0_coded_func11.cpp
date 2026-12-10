// coded_func11  0x231ca0  (188 B)  from em_controller.cpp
// Group 1/2 fetch team_battle_stone_area_get(g,1/0); a null result returns 0.
// Otherwise Emc_env_pos_get(c,pos) then indicate_area_in_check(0x556a10,pos,p).
// Returns the area check result (common path) or 0.  Verified byte-exact.

class classWORK_CORE;

class classEM_CONTROLLER {
public:
    char pad0[0x640];
    classWORK_CORE *mpWork;
};

extern unsigned char DAT_0055f830;
extern unsigned char DAT_00556a10;
extern "C" int Emc_env_char_group_get__FP14classWORK_CORE(classWORK_CORE *);
extern "C" void *team_battle_stone_area_get__14classCOLOSSEUMFi(void *, int);
extern "C" void Emc_env_pos_get__FP18classEM_CONTROLLERPf(classEM_CONTROLLER *, float *);
extern "C" int indicate_area_in_check__15classENEMY_PLOTFPfP25EMPLOT_INDICATE_AREA_WORK(
    void *, float *, void *);

extern "C" int coded_func11__FP18classEM_CONTROLLERiiii(classEM_CONTROLLER *c,
                                                          int a1, int a2, int a3, int a4)
{
    float pos[4];
    void *p = 0;
    switch (Emc_env_char_group_get__FP14classWORK_CORE(c->mpWork)) {
    case 1:
        p = team_battle_stone_area_get__14classCOLOSSEUMFi((void *)&DAT_0055f830, 1);
        if (p == 0)
            return 0;
        break;
    case 2:
        p = team_battle_stone_area_get__14classCOLOSSEUMFi((void *)&DAT_0055f830, 0);
        if (p == 0)
            return 0;
        break;
    }
    Emc_env_pos_get__FP18classEM_CONTROLLERPf(c, pos);
    return indicate_area_in_check__15classENEMY_PLOTFPfP25EMPLOT_INDICATE_AREA_WORK(
        (void *)&DAT_00556a10, pos, p);
}
