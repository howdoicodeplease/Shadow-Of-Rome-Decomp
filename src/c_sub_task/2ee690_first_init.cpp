extern unsigned char g_addr_555810[];
extern unsigned char g_addr_55e7e0[];
extern unsigned char g_addr_55e800[];
extern "C" void retail_data_init__8classMAPFi(void*, int);
extern "C" int retail_init__12classANM_SPRFv(void*);
extern "C" void retail_data_init__15classPAUSE_MENUFv(void*);
extern "C" void retail_data_init__18classBRIEFING_MEMOFv(void*);

class classSUB_TASK {
public:
    void first_init();
};

void classSUB_TASK::first_init()
{
    unsigned int* self = (unsigned int*)this;

  *(unsigned int *)(((char*)self + 0xfb4)) = 0;
  *(unsigned int *)(((char*)self + 0xfb8)) = 0;
  retail_init__12classANM_SPRFv((void*)((void *)(((char*)self + 8))));
  retail_data_init__15classPAUSE_MENUFv((void*)((void*)(void*)g_addr_55e7e0));
  retail_data_init__18classBRIEFING_MEMOFv((void*)((void*)(void*)g_addr_55e800));
  retail_data_init__8classMAPFi((void*)((void*)(void*)g_addr_555810), (int)(0));
  return;

}
