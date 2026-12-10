// coded_func08  0x232420  (112 B)  from c_em_controller.cpp
//
// DWARF: coded_func08__FP18classEM_CONTROLLERiiii (only pCtrl is used).
//   Emc_env_set_no_get(pCtrl);
//   switch (Emc_env_char_group_get(pCtrl->mpCtrl_env_class)) {
//   case 1: if (pCtrl->mpCtrl_env_class == team_battle_reader_get(&DAT_0055f830, 1))
//               return 1;
//           break;
//   case 2: break;
//   }
//   return 0;
//
// Source order is case 1 then case 2: MWCC emits the switch tests in reverse
// source-label order, so retail's `ret == 2` test comes first.  The two
// opt_rebuild pragmas stop MWCC collapsing the pointer comparison into a
// branchless set, and the case-2 `break` shares retail's trailing `return 0`.
// Verified byte-exact.

class classWORK_CORE;

class classEM_CONTROLLER {
public:
    char pad0[0x640];
    classWORK_CORE *mpCtrl_env_class;
};

extern unsigned char DAT_0055f830;
extern "C" int Emc_env_set_no_get__FP18classEM_CONTROLLER(classEM_CONTROLLER *);
extern "C" int Emc_env_char_group_get__FP14classWORK_CORE(classWORK_CORE *);
extern "C" void *team_battle_reader_get__14classCOLOSSEUMFi(void *, int);

#pragma opt_rebuildconditionals off
#pragma opt_rebuildlogicals off

extern "C" int coded_func08__FP18classEM_CONTROLLERiiii(
    classEM_CONTROLLER *pCtrl, int, int, int, int)
{
    Emc_env_set_no_get__FP18classEM_CONTROLLER(pCtrl);
    switch (Emc_env_char_group_get__FP14classWORK_CORE(
                pCtrl->mpCtrl_env_class)) {
    case 1:
        if (pCtrl->mpCtrl_env_class ==
            team_battle_reader_get__14classCOLOSSEUMFi((void *)&DAT_0055f830, 1))
            return 1;
        break;
    case 2:
        break;
    }
    return 0;
}
