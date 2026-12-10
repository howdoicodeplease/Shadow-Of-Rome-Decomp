extern "C" void* retail_get_tex_handle__9classVRAMFUcUi(void*, int, int);
extern "C" int retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE(void*, void*);
extern "C" int retail_anm_data_set__12classANM_SPRFPv(void*, void*);
extern unsigned char DAT_004ecd50;

struct RESULT_HDR {
    char pad[0x10];
    void* model;
};

class classRESULT_TASK {
public:
    int data_set(void* pPtr);
};

int classRESULT_TASK::data_set(void* pPtr)
{
    RESULT_HDR* hdr = (RESULT_HDR*)this;
    int iVar1;
    void *pvVar2;

    iVar1 = retail_anm_data_set__12classANM_SPRFPv((void*)(hdr->model), (void*)(pPtr));
    if (iVar1 == 1) {
        pvVar2 = retail_get_tex_handle__9classVRAMFUcUi((void*)(&DAT_004ecd50), (int)(3), (int)(0x8010));
        retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE((void*)(hdr->model), (void*)(pvVar2));
    }
    return iVar1;
}
