extern "C" void retail_recalc__15classEMNPC_COREFv(void*);

class classWORK_MAN {
public:
    void enemy_recalc();
};

void classWORK_MAN::enemy_recalc()
{
    unsigned int* self = (unsigned int*)this;

  unsigned int *puVar1;
  
  for (puVar1 = *(unsigned int **)(((char*)self + 8)); puVar1 != (unsigned int *)0x0;
      puVar1 = (unsigned int *)*puVar1) {
    if ((*(unsigned char *)puVar1[1] & 8) == 0) {
      retail_recalc__15classEMNPC_COREFv((void*)((unsigned char *)puVar1[1]));
    }
  }
  return;

}
