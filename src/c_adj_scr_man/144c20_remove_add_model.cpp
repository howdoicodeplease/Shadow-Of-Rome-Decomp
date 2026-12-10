extern "C" void retail_free__9classHEAPFPv(void*, void*);
extern "C" void retail_model_work_free__16classADJ_SCR_MANFP18ADJ_SCR_MODEL_WORK(void*, void*);
extern unsigned char DAT_004bd6c0;
typedef struct ADJ_SCR_PRIM_HANDLE ADJ_SCR_PRIM_HANDLE;

class classADJ_SCR_MAN {
public:
    void remove_add_model(ADJ_SCR_PRIM_HANDLE* pHandle);
};

void classADJ_SCR_MAN::remove_add_model(ADJ_SCR_PRIM_HANDLE* pHandle)
{
    unsigned int* self = (unsigned int*)this;

    if ((*(int *)(((char*)self + 0x48)) == 0) && (pHandle != (void *)0x0)) {
        if (*(int *)pHandle != 0) {
            *(unsigned int *)(*(int *)pHandle + 8) = 0;
        }
        retail_model_work_free__16classADJ_SCR_MANFP18ADJ_SCR_MODEL_WORK((void*)(self), (void*)(*(void **)pHandle));
    }
    if (*(void **)(((char*)pHandle + 4)) != (void *)0x0) {
        retail_free__9classHEAPFPv((void*)(&DAT_004bd6c0), (void*)(*(void **)(((char*)pHandle + 4))));
    }
    return;
}
