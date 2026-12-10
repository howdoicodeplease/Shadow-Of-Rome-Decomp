extern "C" int ext_00126f60(int, int);
extern "C" int retail_release__18classWATER_SURFACEFv(void*);
extern unsigned char DAT_004a0e90;

class classWATER_SURFACE;
class classWATER {
public:
    void delete_water(classWATER_SURFACE* pWater);
};

void classWATER::delete_water(classWATER_SURFACE* pWater)
{
    unsigned int* self = (unsigned int*)this;

  if (pWater != (void *)0x0) {
    *(unsigned char *)(((char*)pWater + -0x10)) = 0x2d;
    retail_release__18classWATER_SURFACEFv((void*)(pWater));
    ext_00126f60((int)(&DAT_004a0e90), (int)(pWater));
  }
  return;

}
