// Recovered from em_human_func.cpp: Human_last_func at 0x24fcd0, 204 bytes.

#ifndef RECOVERED_HUMAN_LAST_FUNC_CPP
#define RECOVERED_HUMAN_LAST_FUNC_CPP

extern "C" void retail_pl_protect_timer_ctrl__18classEM_CONTROLLERFv(void*);
extern "C" int retail_Emc_env_call_target_lost_check__FP18classEM_CONTROLLER(void*);
extern "C" int retail_Emc_env_touch_target_lost_check__FP18classEM_CONTROLLER(void*);
extern "C" int retail_Emc_env_damage_target_lost_check__FP18classEM_CONTROLLER(void*);
extern "C" int retail_Emc_env_carry_wep_target_lost_check__FP18classEM_CONTROLLER(void*);
extern "C" int retail_Emc_env_wep_target_lost_check__FP18classEM_CONTROLLER(void*);
extern "C" int retail_Emc_env_character_target_erase_check__FP18classEM_CONTROLLER(void*);
extern "C" int thunk_FUN_00291830(int);


class classEMNPC_EX;
void Human_last_func(classEMNPC_EX* pEm)
{

  void *pvVar1;
  
  pvVar1 = *(void **)(((char*)pEm + 0xa00));
  if (pvVar1 != (void *)0x0) {
    *(float *)(((char*)pvVar1 + 0x644)) = *(float *)(((char*)pEm + 0x73c));
    thunk_FUN_00291830((int)(pvVar1));
    retail_pl_protect_timer_ctrl__18classEM_CONTROLLERFv((void*)(pvVar1));
    retail_Emc_env_character_target_erase_check__FP18classEM_CONTROLLER((void*)(pvVar1));
    retail_Emc_env_wep_target_lost_check__FP18classEM_CONTROLLER((void*)(pvVar1));
    retail_Emc_env_carry_wep_target_lost_check__FP18classEM_CONTROLLER((void*)(pvVar1));
    retail_Emc_env_damage_target_lost_check__FP18classEM_CONTROLLER((void*)(pvVar1));
    retail_Emc_env_touch_target_lost_check__FP18classEM_CONTROLLER((void*)(pvVar1));
    retail_Emc_env_call_target_lost_check__FP18classEM_CONTROLLER((void*)(pvVar1));
    if (*(char *)(((char*)pvVar1 + 0x673)) != '\0') {
      *(unsigned int *)(((char*)pEm + 0x28c)) = *(unsigned int *)(((char*)pEm + 0x28c)) | 0x10;
    } else {
      *(unsigned int *)(((char*)pEm + 0x28c)) = *(unsigned int *)(((char*)pEm + 0x28c)) & 0xffffffef;
    }
    *(unsigned long *)(((char*)pvVar1 + 0xbb0)) =
         *(unsigned long *)(((char*)pEm + 0x20)) & ~*(unsigned long *)(((char*)pEm + 0x28));
    *(unsigned long *)(((char*)pvVar1 + 3000)) =
         *(unsigned long *)(((char*)pEm + 0x30)) & ~*(unsigned long *)(((char*)pEm + 0x38));
  }
  return;

}

#endif
