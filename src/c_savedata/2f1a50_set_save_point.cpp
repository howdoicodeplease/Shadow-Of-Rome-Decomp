extern unsigned char g_addr_4e69e0[];
extern "C" void* retail_get_pl_work_adr__13classWORK_MANFiPA4_f(void*, int, void*);
extern "C" void retail_Save_SaveData__13classSAVEDATAFv(void*);

class classSAVEDATA {
public:
    void set_save_point();
};

void classSAVEDATA::set_save_point()
{
    unsigned int* self = (unsigned int*)this;

  retail_get_pl_work_adr__13classWORK_MANFiPA4_f((void*)((void*)(void*)g_addr_4e69e0), (int)(0), (void*)0);
  retail_Save_SaveData__13classSAVEDATAFv((void*)(self));
  return;

}
