extern unsigned char g_addr_4e7ce0[];
extern "C" void retail_append_info_entry__14classENEMY_MANFP14EM_APPEND_INFO(void*, void*);
extern "C" void retail_append_set_init__14classENEMY_MANFv(void*);
typedef struct EM_APPEND_INFO EM_APPEND_INFO;

class classCOLOSSEUM {
public:
    void em_append_info_reentry(EM_APPEND_INFO* pInfo);
};

void classCOLOSSEUM::em_append_info_reentry(EM_APPEND_INFO* pInfo)
{
    unsigned int* self = (unsigned int*)this;

  retail_append_set_init__14classENEMY_MANFv((void*)((void*)(void*)g_addr_4e7ce0));
  retail_append_info_entry__14classENEMY_MANFP14EM_APPEND_INFO((void*)((void*)(void*)g_addr_4e7ce0), (void*)(pInfo));
  return;

}
