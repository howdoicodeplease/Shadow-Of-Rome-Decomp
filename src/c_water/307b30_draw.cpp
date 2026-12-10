extern "C" void retail_draw__18classWATER_SURFACEFv(void*);

class classWATER {
public:
    void draw();
};

void classWATER::draw()
{
    unsigned int* self = (unsigned int*)this;

  int iVar1;
  
  for (iVar1 = *(int *)(((char*)self + 8)); iVar1 != 0; iVar1 = *(int *)(iVar1 + 4)) {
    retail_draw__18classWATER_SURFACEFv((void*)((void *)(iVar1 + 0x10)));
  }
  return;

}
