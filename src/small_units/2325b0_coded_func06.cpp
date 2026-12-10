// coded_func06  0x2325b0  (152 B)  from em_controller.cpp
// Emc_env_set_no_get; group 1 compares mpWork with team_battle_sub_get(g,1),
// group 2 with flag 0; a mismatch returns 1, otherwise 0.  Switch labels are
// listed case 1 then case 2 (emitted in reverse).  Verified byte-exact.

class classWORK_CORE;

class classEM_CONTROLLER {
public:
    char pad0[0x640];
    classWORK_CORE *mpWork;
};

extern unsigned char DAT_0055f830;
extern "C" void Emc_env_set_no_get__FP18classEM_CONTROLLER(classEM_CONTROLLER *);
extern "C" int Emc_env_char_group_get__FP14classWORK_CORE(classWORK_CORE *);
extern "C" void *team_battle_area_act_get__14classCOLOSSEUMFi(void *, int);
extern "C" void team_battle_area_act_set__14classCOLOSSEUMFiP14classCHARACTER(void *, int, void *);
extern "C" void *team_battle_sub_get__14classCOLOSSEUMFi(void *, int);

extern "C" int coded_func06__FP18classEM_CONTROLLERiiii(classEM_CONTROLLER *c,
                                                          int a1, int a2, int a3, int a4)
{
    Emc_env_set_no_get__FP18classEM_CONTROLLER(c);
    switch (Emc_env_char_group_get__FP14classWORK_CORE(c->mpWork)) {
    case 1:
        {
            classWORK_CORE *wc = c->mpWork;
            if (wc != (classWORK_CORE *)team_battle_sub_get__14classCOLOSSEUMFi(
                           (void *)&DAT_0055f830, 1))
                return 1;
        }
        break;
    case 2:
        {
            classWORK_CORE *wc = c->mpWork;
            if (wc != (classWORK_CORE *)team_battle_sub_get__14classCOLOSSEUMFi(
                           (void *)&DAT_0055f830, 0))
                return 1;
        }
        break;
    }
    return 0;
}
