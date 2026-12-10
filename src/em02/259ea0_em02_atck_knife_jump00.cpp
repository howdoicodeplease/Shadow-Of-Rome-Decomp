extern "C" void retail_com_wep_motion_set__14classCHARACTERFv(void*);
extern "C" void retail_com_attack_param_init__14classCHARACTERFii(void*, int, int);
extern "C" void retail_thread_mask__16classEM_CTRLCODEFi(void*, int);

class IFace {
public:
    virtual void v0();
    virtual void v1();
    virtual int v2(int, int);
};

class classEMNPC_EX;
class classEM_CONTROLLER;
void em02_atck_knife_jump00(classEMNPC_EX* pEm, classEM_CONTROLLER* pCtrl)
{
    *(unsigned long *)(((char*)pEm + 0x20)) = *(unsigned long *)(((char*)pEm + 0x20)) | 0x80000000;
    retail_com_attack_param_init__14classCHARACTERFii((void*)(pEm), (int)(2), (int)(10));
    retail_thread_mask__16classEM_CTRLCODEFi((void*)(pCtrl), (int)(0));
    retail_com_wep_motion_set__14classCHARACTERFv((void*)(pEm));

    void* object = *(void **)(((char*)pEm + 0x21c));
    ((IFace*)object)->v2(0xa3a, 0x40);

    *(unsigned char *)(((char*)pEm + 0x71d)) = *(unsigned char *)(((char*)pEm + 0x71d)) & 0xcf;
    *(unsigned char *)(((char*)pCtrl + 0x631)) = *(unsigned char *)(((char*)pCtrl + 0x631)) + 1;
    return;
}
