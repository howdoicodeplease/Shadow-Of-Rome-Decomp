extern "C" void retail_gnd_man_update__13classWORK_MANFi(void*, int);
extern "C" void retail_free_main__13classWORK_MANFP14classOBJ_MODEL(void*, void*);
extern "C" void retail_weapon_main__11classWEAPONFv(void*);
extern unsigned char DAT_004e69e0;

class classWORK_MAN {
public:
    void weapon_move();
};

void classWORK_MAN::weapon_move()
{
    unsigned int* self = (unsigned int*)this;

  unsigned int *puVar1;
  unsigned char *pbVar2;
  
  retail_gnd_man_update__13classWORK_MANFi((void*)(self), (int)(4));
  for (puVar1 = *(unsigned int **)(((char*)self + 0x10)); puVar1 != (unsigned int *)0x0;
      puVar1 = (unsigned int *)*puVar1) {
    pbVar2 = (unsigned char*)((unsigned char *)puVar1[1]);
    if ((*pbVar2 & 8) == 0) {
      retail_weapon_main__11classWEAPONFv((void*)(pbVar2));
    }
    else {
      retail_free_main__13classWORK_MANFP14classOBJ_MODEL((void*)(&DAT_004e69e0), (void*)(pbVar2));
    }
  }
  return;

}
