extern "C" void retail_gnd_man_update__13classWORK_MANFi(void*, int);
extern "C" void retail_free_main__13classWORK_MANFP14classOBJ_MODEL(void*, void*);
extern "C" void retail_om_main__7classOMFv(void*);
extern unsigned char DAT_004e69e0;

class classWORK_MAN {
public:
    void om_move();
};

void classWORK_MAN::om_move()
{
    unsigned int* self = (unsigned int*)this;

  unsigned int *puVar1;
  unsigned char *pbVar2;
  
  retail_gnd_man_update__13classWORK_MANFi((void*)(self), (int)(8));
  for (puVar1 = *(unsigned int **)(((char*)self + 0x20)); puVar1 != (unsigned int *)0x0;
      puVar1 = (unsigned int *)*puVar1) {
    pbVar2 = (unsigned char*)((unsigned char *)puVar1[1]);
    if ((*pbVar2 & 8) == 0) {
      retail_om_main__7classOMFv((void*)(pbVar2));
    }
    else {
      retail_free_main__13classWORK_MANFP14classOBJ_MODEL((void*)(&DAT_004e69e0), (void*)(pbVar2));
    }
  }
  return;

}
