extern unsigned char g_addr_4e7ce0[];
extern unsigned char g_addr_526aa0[];
extern unsigned char g_addr_5558d0[];
extern "C" void retail_world_init__14classENEMY_MANFv(void*);
extern "C" void retail_init__19classWORLD_UNIT_MANFv(void*);
extern "C" void retail_world_init__15classWEAPON_MANFv(void*);

class classAREA {
public:
    int world_init();
};

int classAREA::world_init()
{
    unsigned int* self = (unsigned int*)this;

  retail_init__19classWORLD_UNIT_MANFv((void*)((void*)(void*)g_addr_526aa0));
  retail_world_init__14classENEMY_MANFv((void*)((void*)(void*)g_addr_4e7ce0));
  retail_world_init__15classWEAPON_MANFv((void*)((void*)(void*)g_addr_5558d0));
  return -1;

}
