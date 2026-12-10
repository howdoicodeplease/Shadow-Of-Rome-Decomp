extern "C" void retail_free__13classWORK_MANFP14classOBJ_MODEL(void*, void*);
extern "C" void retail_weapon_quit__11classWEAPONFv(void*);
extern unsigned char DAT_004e69e0;

class classPLAYER {
public:
    void core_erase();
};

void classPLAYER::core_erase()
{
    unsigned int* self = (unsigned int*)this;

  int iVar2 = 0;
  void *pvVar1 = (void*)((void*)self);
  do {
    if (*(void **)(((char*)pvVar1 + 0x51c)) != (void *)0x0) {
      retail_weapon_quit__11classWEAPONFv((void*)(*(void **)(((char*)pvVar1 + 0x51c))));
    }
    iVar2 = iVar2 + 1;
    pvVar1 = (void*)((void *)(((char*)pvVar1 + 4)));
  } while (iVar2 < 0xd);
  retail_free__13classWORK_MANFP14classOBJ_MODEL((void*)(&DAT_004e69e0), (void*)(self));
  return;

}
