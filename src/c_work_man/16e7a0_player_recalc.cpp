extern "C" void retail_recalc__11classPLAYERFv(void*);

class classWORK_MAN {
public:
    void player_recalc();
};

void classWORK_MAN::player_recalc()
{
    unsigned int* self = (unsigned int*)this;

  unsigned int *puVar1;
  
  for (puVar1 = *(unsigned int **)self; puVar1 != (unsigned int *)0x0; puVar1 = (unsigned int *)*puVar1
      ) {
    if ((*(unsigned char *)puVar1[1] & 8) == 0) {
      retail_recalc__11classPLAYERFv((void*)((unsigned char *)puVar1[1]));
    }
  }
  return;

}
