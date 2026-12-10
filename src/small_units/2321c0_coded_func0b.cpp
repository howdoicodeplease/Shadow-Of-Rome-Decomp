// coded_func0b  0x2321c0  (124 B)  from em_controller.cpp
// Emc_env_set_no_get(c); group result 2 calls team_battle_area_act_set(colosseum,0,wc),
// result 1 calls it with 1; always returns 0.  The +0x640 member must be
// named (raw casts create a c+0x640 address temp/s1 save), and the switch
// labels are listed case 1 then case 2 because MWCC emits compares in
// reverse label order.  Verified byte-exact.

class classWORK_CORE;

class classEM_CONTROLLER {
public:
    char pad0[0x640];
    classWORK_CORE *mpWork;
};

extern unsigned char DAT_0055f830;
extern "C" void Emc_env_set_no_get__FP18classEM_CONTROLLER(classEM_CONTROLLER *);
extern "C" int Emc_env_char_group_get__FP14classWORK_CORE(classWORK_CORE *);
extern "C" void team_battle_area_act_set__14classCOLOSSEUMFiP14classCHARACTER(void *, int, void *);
extern "C" void team_battle_sub_free__14classCOLOSSEUMFiP14classCHARACTER(void *, int, void *);
extern "C" void team_battle_sub_set__14classCOLOSSEUMFiP14classCHARACTER(void *, int, void *);

extern "C" int coded_func0b__FP18classEM_CONTROLLERiiii(classEM_CONTROLLER *c, int a1, int a2, int a3, int a4)
{
    Emc_env_set_no_get__FP18classEM_CONTROLLER(c);
    switch (Emc_env_char_group_get__FP14classWORK_CORE(c->mpWork)) {
    case 1:
        team_battle_area_act_set__14classCOLOSSEUMFiP14classCHARACTER((void *)&DAT_0055f830, 1, c->mpWork);
        break;
    case 2:
        team_battle_area_act_set__14classCOLOSSEUMFiP14classCHARACTER((void *)&DAT_0055f830, 0, c->mpWork);
        break;
    }
    return 0;
}
