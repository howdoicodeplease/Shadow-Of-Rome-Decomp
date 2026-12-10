extern "C" void* retail_get_tex_handle__9classVRAMFUcUi(void*, int, int);
extern "C" int retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE(void*, void*);
extern "C" int retail_anm_data_set__12classANM_SPRFPv(void*, void*);
extern unsigned char DAT_004ecd50;

struct STORY_HDR {
    char pad[0x18];
    void* field;
};

class classSTORY_TASK {
public:
    int data_set(void* pPtr);
};

int classSTORY_TASK::data_set(void* pPtr)
{
    STORY_HDR* hdr = (STORY_HDR*)this;
    int iVar1;
    void *pvVar2;

    iVar1 = retail_anm_data_set__12classANM_SPRFPv((void*)(&hdr->field), (void*)(pPtr));
    if (iVar1 == 1) {
        pvVar2 = retail_get_tex_handle__9classVRAMFUcUi((void*)(&DAT_004ecd50), (int)(3), (int)(0xa10));
        retail_tex_data_set__12classANM_SPRFP15classTEX_HANDLE((void*)(&hdr->field), (void*)(pvVar2));
    }
    return iVar1;
}
