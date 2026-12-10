extern "C" void* retail_get_hit_work_adr__8classHITFi(void*, int);
extern "C" void retail_com_damage_param_get__14classCHARACTERFi(void*, int);

class classEMNPC_CORE {
public:
    void damage_param_get(int id);
};

void classEMNPC_CORE::damage_param_get(int id)
{
    unsigned int* self = (unsigned int*)this;

  void *pvVar1;
  
  retail_com_damage_param_get__14classCHARACTERFi((void*)(self), (int)(id));
  pvVar1 = retail_get_hit_work_adr__8classHITFi((void*)((void *)(((char*)self + 0x430))), (int)(id));
  *(unsigned int *)(((char*)self + 0x47c)) = *(unsigned int *)(((char*)pvVar1 + 0xa0));
  *(unsigned int *)(((char*)self + 0x480)) = *(unsigned int *)(((char*)pvVar1 + 0xa4));
  return;

}
