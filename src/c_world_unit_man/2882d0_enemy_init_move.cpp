extern "C" void retail_unit_main__15classEMNPC_UNITFv(void*);

class classWORLD_UNIT_MAN {
public:
    void enemy_init_move();
};

void classWORLD_UNIT_MAN::enemy_init_move()
{
    unsigned int* self = (unsigned int*)this;

  unsigned int *puVar1;
  
  for (puVar1 = *(unsigned int **)(((char*)self + 8)); puVar1 != (unsigned int *)0x0;
      puVar1 = (unsigned int *)*puVar1) {
    if ((*(unsigned char *)puVar1[1] & 0xc) == 0) {
      retail_unit_main__15classEMNPC_UNITFv((void*)((unsigned char *)puVar1[1]));
    }
  }
  return;

}
