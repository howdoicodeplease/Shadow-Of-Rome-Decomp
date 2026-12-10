// Recovered from c_world_route.cpp: route_area_same_make at 0x297c50, 288 bytes.

#ifndef RECOVERED_ROUTE_AREA_SAME_MAKE_CPP
#define RECOVERED_ROUTE_AREA_SAME_MAKE_CPP

extern unsigned short g_addr_4be2e8;
extern unsigned char g_addr_526f20[];
extern "C" int retail_world_route_area_get__14classWORLD_MAPFiPfi(void*, int, void*, int);
extern "C" int retail_local_route_area_get__14classWORLD_MAPFiPf(void*, int, void*);

class classWORLD_ROUTE {
public:
    int route_area_same_make(int s_area_no, float* s_pos, int g_area_no, float* g_pos);
};

int classWORLD_ROUTE::route_area_same_make(int s_area_no, float* s_pos, int g_area_no, float* g_pos)
{
    unsigned int* self = (unsigned int*)this;

  int iVar1;
  int iVar2;
  
  if (s_area_no == -1) {
    s_area_no = g_addr_4be2e8;
  }
  if (g_area_no == -1) {
    g_area_no = g_addr_4be2e8;
  }
  if (s_area_no == g_area_no) {
    iVar1 = retail_local_route_area_get__14classWORLD_MAPFiPf((void*)((void*)(void*)g_addr_526f20), (int)(s_area_no), (void*)(s_pos));
    if (iVar1 < 1) {
      return -1;
    }
    iVar2 = retail_local_route_area_get__14classWORLD_MAPFiPf((void*)((void*)(void*)g_addr_526f20), (int)(g_area_no), (void*)(g_pos));
    if (iVar2 < 1) {
      return -2;
    }
    if (iVar1 == iVar2) {
      return 2;
    }
  }
  else {
    iVar1 = retail_world_route_area_get__14classWORLD_MAPFiPfi((void*)((void*)(void*)g_addr_526f20), (int)(s_area_no), (void*)(s_pos), (int)(0));
    if (iVar1 < 0) {
      return -1;
    }
    iVar2 = retail_world_route_area_get__14classWORLD_MAPFiPfi((void*)((void*)(void*)g_addr_526f20), (int)(g_area_no), (void*)(g_pos), (int)(0));
    if (iVar2 < 0) {
      return -2;
    }
    if (iVar1 == iVar2) {
      return 2;
    }
  }
  return 0;

}

#endif
