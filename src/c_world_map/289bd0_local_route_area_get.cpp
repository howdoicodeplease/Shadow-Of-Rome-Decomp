extern "C" int retail_grid_info_get__14classWORLD_MAPFiPf(void*, int, void*);

class classWORLD_MAP {
public:
    int local_route_area_get(int area_no, float* pos);
};

int classWORLD_MAP::local_route_area_get(int area_no, float* pos)
{
    unsigned int* self = (unsigned int*)this;

  unsigned int uVar1;
  
  uVar1 = retail_grid_info_get__14classWORLD_MAPFiPf((void*)(self), (int)(area_no), (void*)(pos));
  if (uVar1 == 0xffffffff) {
    uVar1 = 0;
  }
  else {
    uVar1 = uVar1 & 0xff;
  }
  return uVar1;

}
